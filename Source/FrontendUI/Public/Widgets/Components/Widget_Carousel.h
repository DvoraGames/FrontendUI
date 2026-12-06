// DvoraGames All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "CommonButtonBase.h"
#include "FrontendTypes/FrontendEnumTypes.h"
#include "Widget_Carousel.generated.h"

class UFrontendCommonWidgetCarousel;
class UWidget_CarouselOption;
class UCommonTextBlock;
class UCommonAnimatedSwitcher;

// Direção da rotação do Carousel
enum class ECarouselDirection : uint8
{
	Right,
	Left,
};

/**
 * UWidget_Carousel
 *
 * Widget de Carousel animado — navega entre opções via Common Animated Switcher
 * com suporte a loop infinito e input de navegação por gamepad/teclado.
 */
UCLASS(meta = (DisableNativeTick))
class FRONTENDUI_API UWidget_Carousel : public UCommonButtonBase
{
	GENERATED_BODY()
	
public:
	explicit UWidget_Carousel(const FObjectInitializer& ObjectInitializer);
	
	//~ Begin UCommonButtonBase Interface
	virtual bool Initialize() override;
	//~ End UCommonButtonBase Interface
	
	//** ----------------------------------
	//** Navigation
	//** ----------------------------------

	// Intercepta input de navegação do gamepad/teclado para acionar ShiftLeft/Right
	virtual FNavigationReply NativeOnNavigation(const FGeometry& MyGeometry, const FNavigationEvent& InNavigationEvent, const FNavigationReply& InDefaultReply) override;
	
	// Delegate para customizar o comportamento de navegação externamente
	FNavigationDelegate OnNavigation;
	
	// Processa o input de navegação e retorna o widget de destino
	TSharedPtr<SWidget> HandleNavigation(EUINavigation UINavigation);
	
	//** ----------------------------------
	//** Behavior
	//** ----------------------------------
	
	// Cria os slots do Switcher com base nos textos fornecidos
	UFUNCTION(BlueprintCallable, Category="Behavior")
	void PopulateCarouselLabels(const TArray<FText>& Labels, int32 InitialSelectedIndex = 0);
	
	// Seleciona a opção pelo índice
	UFUNCTION(BlueprintCallable, Category="Behavior")
	void SetSelectedByIndex(int32 InIndexValue);
	
	// Retorna o índice da opção atualmente selecionada
	UFUNCTION(BlueprintCallable, Category="Behavior")
	int32 GetSelectedIndex() const;
	
	// Seleciona a opção pelo texto
	UFUNCTION(BlueprintCallable, Category="Behavior")
	void SetSelectedByText(const FText& InTextValue);
	
	// Retorna o texto da opção atualmente selecionada
	UFUNCTION(BlueprintCallable, Category="Behavior")
	FText GetSelectedText() const;
	
	// Navega para a opção anterior
	UFUNCTION(BlueprintCallable, Category="Behavior")
	void ShiftLeft();
	
	// Navega para a próxima opção
	UFUNCTION(BlueprintCallable, Category="Behavior")
	void ShiftRight();
	
	// Retorna todos os TextBlocks dos slots do Carousel (Usado para aplicar estilo via BP)
	UFUNCTION(BlueprintPure, Category="Behavior")
	TArray<UCommonTextBlock*> GetCarouselTextBlocks() const;
	
	//** ----------------------------------
	//** Delegates
	//** ----------------------------------
	
	// Evento(Delegate) nativo — disparado ao rotacionar com índice e flag de navegação por input
	DECLARE_EVENT_TwoParams(UWidget_Carousel, FCarouselRotated, int32, bool)
	FCarouselRotated OnRotatedEvent;
	
protected:
	
	//** ----------------------------------
	//** Handlers
	//** ----------------------------------
	
	// Executa a rotação na direção informada e dispara os delegates
	void ShiftInternal(ECarouselDirection Direction, bool bFromNavigation);
	
	//** ----------------------------------
	//** Blueprint Events
	//** ----------------------------------
	
	// Evento Blueprint disparado após popular os slots
	UFUNCTION(BlueprintImplementableEvent, Category = Events, meta = (DisplayName = "On Options Populated"))
	void BP_OnOptionsPopulated(int32 Count);
	
	// Evento Blueprint disparado ao selecionar uma opção
	UFUNCTION(BlueprintImplementableEvent, Category = Events, meta = (DisplayName = "On Options Selected"))
	void BP_OnOptionSelected(int32 Index);
	
	//** ----------------------------------
	//** Bound Widget
	//** ----------------------------------
	
	// Common Animated Switcher customizado que exibe os slots do Carousel
	UPROPERTY(BlueprintReadOnly, Category = CommonCarousel, meta=(BindWidget))
	TObjectPtr<UFrontendCommonWidgetCarousel> FrontendWidgetCarousel_MyCarousel;
	
	//** ----------------------------------
	//** Runtime Data
	//** ----------------------------------
	
	// Array de textos das opções populadas
	TArray<FText> OptionsLabels;
	
	// Classe do widget de opção instanciada para cada slot
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UWidget_CarouselOption> OptionWidgetClass;
	
	// Índice da opção atualmente selecionada
	int32 SelectedIndex = 0;
	
	// Armazena o LoopMode original configurado no Widget para restaurá-lo ao reciclar a entry
	TOptional<ECarouselLoopMode> DefaultLoopMode;
	
	// Função Helper que instancia e configura um slot de opção com o texto fornecido
	UWidget_CarouselOption* CreateCarouselOption(const FText& InText) const;
	
	// Atualiza a visibilidade dos slots para manter visível apenas o item ativo (e o anterior durante transição)
	void UpdateOptionsVisibility(int32 PrimaryIndex, int32 SecondaryIndex = INDEX_NONE) const;
	
	// Verifica periodicamente se a transição terminou para ocultar o slot anterior
	void CheckTransitionFinished();

	// Handle do timer que monitora o fim da animação de transição do carrossel
	FTimerHandle TransitionVisibilityTimerHandle;
};
