#include "Character/CarpenterCharacter.h"
#include "Character/CarpenterCharacterTypes.h"
#include "Components/CapsuleComponent.h"
#include "Components/SphereComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Actors/InteractableActor.h"
#include "Actors/Derived/PickupItem.h"
#include "Actors/Derived/CarvingMachine.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"

ACarpenterCharacter::ACarpenterCharacter()
	: CurrentCharacterState(ECarpenterCharacterState::ECS_Normal)
{
	PrimaryActorTick.bCanEverTick = false;

	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.0f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 640.f, 0.f);
	GetCharacterMovement()->bConstrainToPlane = true;
	GetCharacterMovement()->bSnapToPlaneAtStart = true;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->SetUsingAbsoluteRotation(true);
	CameraBoom->TargetArmLength = 800.f;
	CameraBoom->SetRelativeRotation(FRotator(-60.f, 0.f, 0.f));
	CameraBoom->bDoCollisionTest = false;

	TopDownCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("TopDownCamera"));
	TopDownCameraComponent->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	TopDownCameraComponent->bUsePawnControlRotation = false;

	InteractionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("InteractionSphere"));
	InteractionSphere->SetupAttachment(RootComponent);
	InteractionSphere->SetSphereRadius(80.f);
	InteractionSphere->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	InteractionSphere->SetCollisionResponseToAllChannels(ECR_Ignore);
	InteractionSphere->SetCollisionResponseToChannel(ECC_WorldDynamic, ECR_Overlap);
	InteractionSphere->OnComponentBeginOverlap.AddDynamic(this, &ACarpenterCharacter::OnInteractionSphereBeginOverlap);
	InteractionSphere->OnComponentEndOverlap.AddDynamic(this, &ACarpenterCharacter::OnInteractionSphereEndOverlap);
}

void ACarpenterCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (APlayerController* PlayerController = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(MappingContext, 0);
		}
	}
}

void ACarpenterCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent);
	EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ACarpenterCharacter::Move);
	EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Started, this, &ACarpenterCharacter::HandleInteractInput);
}

void ACarpenterCharacter::Move(const FInputActionValue& Value)
{
	const FVector2D MovementVector = Value.Get<FVector2D>();

	if (IsSelecting())
	{
		HandleSelectionInput(MovementVector);
		return;
	}

	HandleWorldMovement(MovementVector);
}

void ACarpenterCharacter::HandleInteractInput()
{
	if (CurrentInteractableActor)
	{
		ServerInteract(CurrentInteractableActor);
		return;
	}

	if (IsCarryingItem())
	{
		ServerDropCurrentItem();
	}
}

void ACarpenterCharacter::HandleWorldMovement(const FVector2D& MovementVector)
{
	if (!Controller || !TopDownCameraComponent)
	{
		return;
	}

	FVector CameraForward = TopDownCameraComponent->GetForwardVector();
	FVector CameraRight = TopDownCameraComponent->GetRightVector();

	CameraForward.Z = 0.f;
	CameraRight.Z = 0.f;
	CameraForward.Normalize();
	CameraRight.Normalize();

	AddMovementInput(CameraForward, MovementVector.Y);
	AddMovementInput(CameraRight, MovementVector.X);
}

void ACarpenterCharacter::HandleSelectionInput_Implementation(const FVector2D& MovementVector)
{
	if (FMath::Abs(MovementVector.X) < 0.5f || bSelectionInput)
	{
		return;
	}

	bSelectionInput = true;

	FTimerHandle SelectionTimer;
	GetWorldTimerManager().SetTimer(SelectionTimer, this, &ACarpenterCharacter::StopSelection, 0.2f, false);

	if (ACarvingMachine* CarvingMachine = Cast<ACarvingMachine>(CurrentInteractableActor))
	{
		CarvingMachine->ServerHandleSelectionInput(this, MovementVector.X);
	}
}

void ACarpenterCharacter::StopSelection()
{
	bSelectionInput = false;
}

void ACarpenterCharacter::ServerInteract_Implementation(AInteractableActor* TargetActor)
{
	if (!IsValid(TargetActor) || !TargetActor->CanInteract(this))
	{
		return;
	}

	TargetActor->Interact(this);
}

void ACarpenterCharacter::ServerDropCurrentItem_Implementation()
{
	DropCurrentItem();
}

void ACarpenterCharacter::OnInteractionSphereBeginOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult)
{
	if (AInteractableActor* InteractableActor = Cast<AInteractableActor>(OtherActor))
	{
		CurrentInteractableActor = InteractableActor;
	}
}

void ACarpenterCharacter::OnInteractionSphereEndOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex)
{
	CurrentInteractableActor = nullptr;

	TArray<AActor*> OverlappingActors;
	InteractionSphere->GetOverlappingActors(OverlappingActors, AInteractableActor::StaticClass());

	for (AActor* Actor : OverlappingActors)
	{
		if (Actor != OtherActor)
		{
			CurrentInteractableActor = Cast<AInteractableActor>(Actor);
			break;
		}
	}
}

void ACarpenterCharacter::OnRep_CurrentCarriedItem(APickupItem* PreviousCarriedItem)
{
	if (PreviousCarriedItem && PreviousCarriedItem != CurrentCarriedItem)
	{
		PreviousCarriedItem->SetDroppedState();
	}

	if (CurrentCarriedItem)
	{
		CurrentCarriedItem->SetCarriedState(this);
	}

	UpdateCharacterState();

	if (IsLocallyControlled())
	{
		PlayPickupSound();
	}
}

void ACarpenterCharacter::SetCarriedItem(APickupItem* NewItem)
{
	if (CurrentCarriedItem == NewItem)
	{
		return;
	}

	APickupItem* PreviousItem = CurrentCarriedItem;
	CurrentCarriedItem = NewItem;
	OnRep_CurrentCarriedItem(PreviousItem);
}

void ACarpenterCharacter::ClearCarriedItem()
{
	SetCarriedItem(nullptr);
}

void ACarpenterCharacter::DropCurrentItem()
{
	if (!HasAuthority() || !CurrentCarriedItem)
	{
		return;
	}

	APickupItem* ItemToDrop = CurrentCarriedItem;
	ClearCarriedItem();

	FVector DropLocation = GetActorLocation() + (GetActorForwardVector() * 80.f);
	DropLocation.Z = 32.f;

	FRotator DropRotation = GetActorForwardVector().Rotation();
	DropRotation.Pitch = 0.f;
	DropRotation.Roll = 0.f;

	ItemToDrop->SetActorLocationAndRotation(DropLocation, DropRotation);
}

bool ACarpenterCharacter::IsCarryingItem() const
{
	return CurrentCarriedItem != nullptr;
}

bool ACarpenterCharacter::IsCarryingShapedItem() const
{
	return CurrentCarriedItem && CurrentCarriedItem->IsShaped();
}

bool ACarpenterCharacter::IsSelecting() const
{
	return CurrentCharacterState == ECarpenterCharacterState::ECS_Selecting;
}

void ACarpenterCharacter::UpdateCharacterState()
{
	if (CurrentCharacterState == ECarpenterCharacterState::ECS_Selecting)
	{
		return;
	}

	CurrentCharacterState = CurrentCarriedItem
		? ECarpenterCharacterState::ECS_Carrying
		: ECarpenterCharacterState::ECS_Normal;
}

void ACarpenterCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ACarpenterCharacter, CurrentCarriedItem);
	DOREPLIFETIME(ACarpenterCharacter, CurrentCharacterState);
}

void ACarpenterCharacter::EnterSelectingState()
{
	if (HasAuthority())
	{
		CurrentCharacterState = ECarpenterCharacterState::ECS_Selecting;
	}
}

void ACarpenterCharacter::ExitSelectingState()
{
	if (HasAuthority())
	{
		CurrentCharacterState = CurrentCarriedItem
			? ECarpenterCharacterState::ECS_Carrying
			: ECarpenterCharacterState::ECS_Normal;
	}
}

bool ACarpenterCharacter::TryReceiveItem(APickupItem* Item)
{
	if (!CheckPickable(Item))
	{
		return false;
	}

	SetCarriedItem(Item);
	return true;
}

APickupItem* ACarpenterCharacter::RemoveCurrentCarriedItem()
{
	if (!HasAuthority() || !CurrentCarriedItem)
	{
		return nullptr;
	}

	APickupItem* RemovedItem = CurrentCarriedItem;
	ClearCarriedItem();
	return RemovedItem;
}

bool ACarpenterCharacter::CheckPickable(APickupItem* Item)
{
	return HasAuthority() && IsValid(Item) && !CurrentCarriedItem;
}

void ACarpenterCharacter::ClientPlayPickupSound_Implementation()
{
	PlayPickupSound();
}

void ACarpenterCharacter::PlayPickupSound()
{
	if (PickupSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, PickupSound, GetActorLocation());
	}
}
