// DvoraGames All Rights Reserved


#include "Widgets/Components/Widget_CarouselOption.h"

#include "CommonTextBlock.h"

void UWidget_CarouselOption::NativePreConstruct()
{
	Super::NativePreConstruct();
	
	// Atualiza o texto de preview no Designer caso um DefaultOptionText tenha sido configurado.
	if (CommonText_OptionText && !DefaultOptionText.IsEmpty())
	{
		CommonText_OptionText->SetText(DefaultOptionText);
	}
}

void UWidget_CarouselOption::SetOptionText(const FText& Text) const
{
	// Atualiza o texto exibido pelo CommonTextBlock interno.
	if (CommonText_OptionText)
	{
		CommonText_OptionText->SetText(Text);
	}
}
