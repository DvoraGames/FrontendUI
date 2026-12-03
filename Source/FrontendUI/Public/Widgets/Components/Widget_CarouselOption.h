// DvoraGames All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Widget_CarouselOption.generated.h"

class UCommonTextBlock;

/**
* UWidget_CarouselOption
*
* Widget de slot individual exibido dentro do Carousel.
* Encapsula o CommonTextBlock da opção e permite definir um texto de preview no Designer.
*/
UCLASS(Abstract, BlueprintType, meta=(DisableNativeTick))
class FRONTENDUI_API UWidget_CarouselOption : public UUserWidget
{
	GENERATED_BODY()
	
public:
	// Define o texto exibido neste slot do Carousel.
	void SetOptionText(const FText& Text) const;
	
	// Retorna o CommonTextBlock interno para aplicação de estilo via Blueprint.
	UCommonTextBlock* GetTextBlock() const { return CommonText_OptionText; }

protected:
	//~ Begin UUserWidget Interface
	// Aplica o texto padrão de preview tanto no Designer quanto na inicialização do widget.
	virtual void NativePreConstruct() override;
	//~ End UUserWidget Interface

private:
	// Texto padrão exibido como preview no Designer antes de o Carousel ser populado em runtime.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Design", meta = (AllowPrivateAccess = "true"))
	FText DefaultOptionText;

	// TextBlock vinculado que exibe o rótulo desta opção.
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget, AllowPrivateAccess = "true"))
	UCommonTextBlock* CommonText_OptionText;
};
