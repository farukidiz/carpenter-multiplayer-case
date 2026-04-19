#include "Widget/MachineWidget.h"
#include "Components/Image.h"

void UMachineWidget::NativeConstruct()
{
	Super::NativeConstruct();
	SetVisibility(ESlateVisibility::Hidden);
}

void UMachineWidget::UpdateSelectionWidget(bool bShouldBeVisible, int32 SelectionIndex)
{
	if (!SelectionImage)
	{
		return;
	}

	if (!bShouldBeVisible)
	{
		SetVisibility(ESlateVisibility::Hidden);
		return;
	}

	SetVisibility(ESlateVisibility::Visible);

	if (SelectionImages.IsValidIndex(SelectionIndex) && SelectionImages[SelectionIndex])
	{
		SelectionImage->SetBrushFromTexture(SelectionImages[SelectionIndex]);
	}
}
