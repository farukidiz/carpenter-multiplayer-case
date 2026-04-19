#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MachineWidget.generated.h"

class UImage;
class UTexture2D;

UCLASS()
class CARPENTER_API UMachineWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable)
	void UpdateSelectionWidget(bool bShouldBeVisible, int32 SelectionIndex);

protected:
	virtual void NativeConstruct() override;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> SelectionImage;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Machine Widget")
	TArray<TObjectPtr<UTexture2D>> SelectionImages;
};
