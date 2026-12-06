// DvoraGames All Rights Reserved

#include "Widgets/Components/Widget_Carousel.h"

#include "CommonTextBlock.h"
#include "Blueprint/WidgetTree.h"
#include "Widgets/Components/Widget_CarouselOption.h"
#include "FrontendTypes/FrontendEnumTypes.h"
#include "Widgets/Components/FrontendCommonWidgetCarousel.h"

UWidget_Carousel::UWidget_Carousel(const FObjectInitializer& ObjectInitializer)
{
	// Permite que o widget receba foco para input de navegação
	SetIsFocusable(true);
}

bool UWidget_Carousel::Initialize()
{
	if (Super::Initialize())
	{
		// Vincula o handler de navegação ao delegate de input direcional
		OnNavigation.BindUObject(this, &UWidget_Carousel::HandleNavigation);
		
		return true;
	}
	
	return false;
}

void UWidget_Carousel::PopulateCarouselLabels(const TArray<FText>& Labels, const int32 InitialSelectedIndex)
{
	if (!FrontendWidgetCarousel_MyCarousel) return;
	
	// Cancela qualquer verificação de transição pendente antes de reconstruir os slots
	if (const UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(TransitionVisibilityTimerHandle);
	}
	
	// Guarda o LoopMode original na primeira vez para não perdê-lo quando a entry for reciclada
	if (!DefaultLoopMode.IsSet())
	{
		DefaultLoopMode = FrontendWidgetCarousel_MyCarousel->GetLoopMode();
	}
	
	// Guarda os textos do Array do parametro em um novo Array
	OptionsLabels = Labels;
	
	// Se estiver em Infinite com menos de 3 opções, usa Wrap temporariamente; caso contrário restaura o padrão
	const ECarouselLoopMode EffectiveLoopMode = (DefaultLoopMode.GetValue() == ECarouselLoopMode::Infinite && OptionsLabels.Num() < 3)
		? ECarouselLoopMode::Wrap
		: DefaultLoopMode.GetValue();
	FrontendWidgetCarousel_MyCarousel->SetLoopMode(EffectiveLoopMode);
	
	// Limpa transição pendente, reseta o índice ativo e remove os slots antigos antes de repopular.
	FrontendWidgetCarousel_MyCarousel->ResetTransition();
	FrontendWidgetCarousel_MyCarousel->SetActiveWidgetIndex(0);
	FrontendWidgetCarousel_MyCarousel->ClearChildren();
	
	// Cria os novos slots para cada opção.
	for (const FText& Label : OptionsLabels)
	{
		if (UWidget_CarouselOption* OptionWidget = CreateCarouselOption(Label))
		{
			FrontendWidgetCarousel_MyCarousel->AddChild(OptionWidget);
		}
	}
	
	SelectedIndex = 0;
	if (!OptionsLabels.IsEmpty())
	{
		const int32 SafeInitialIndex = OptionsLabels.IsValidIndex(InitialSelectedIndex) ? InitialSelectedIndex : 0;
		SetSelectedByIndex(SafeInitialIndex);
		
		// Garante posicionamento instantâneo no índice inicial sem animação residual.
		FrontendWidgetCarousel_MyCarousel->ResetTransition();
		
		// Deixa visível apenas a opção inicial e oculta as demais para evitar sobreposição
		UpdateOptionsVisibility(SelectedIndex);
	}
	
	// Notifica o Blueprint que a população foi concluída
	BP_OnOptionsPopulated(OptionsLabels.Num());
}

void UWidget_Carousel::SetSelectedByIndex(int32 InIndexValue)
{
	// Aborta com um log se o Array OptionsLabels não tiver um indice valido
	if (!FrontendWidgetCarousel_MyCarousel || !OptionsLabels.IsValidIndex(InIndexValue))
	{
		UE_LOG(LogTemp, Warning, TEXT("Trying to set CommonCarousel to an out of bounds index: %i"), InIndexValue);
		return;
	}
	
	// Seleciona o slot com base no Indice passado
	FrontendWidgetCarousel_MyCarousel->SetActiveWidgetIndex(InIndexValue);
	
	// Define que o indice selecionado é o do parametro (sem offset)
	SelectedIndex = InIndexValue;
	
	UpdateOptionsVisibility(SelectedIndex);
	
	// Notifica o Blueprint a opção selecionada
	BP_OnOptionSelected(SelectedIndex);
}

int32 UWidget_Carousel::GetSelectedIndex() const
{
	// Retorna o indice selecionado
	return SelectedIndex;
}

void UWidget_Carousel::SetSelectedByText(const FText& InTextValue)
{
	// Busca e armazena o índice da primeira opção cujo texto seja igual ao procurado
	const int32 FoundIndex = OptionsLabels.IndexOfByPredicate(
		[&InTextValue](const FText& TextItem)->bool
		{
			// Retorna true se o texto do item for igual ao procurado
			return TextItem.EqualTo(InTextValue);
		}
		);
	
	// Se encontrou:
	if (FoundIndex != INDEX_NONE)
	{
		// Atualiza o índice interno e dispara os eventos do rotator
		SetSelectedByIndex(FoundIndex);
	}
}

FText UWidget_Carousel::GetSelectedText() const
{
	if (OptionsLabels.IsValidIndex(SelectedIndex))
	{
		// Retorna o texto da opção correspondente ao índice selecionado
		return OptionsLabels[SelectedIndex];
	}
	
	// Retorna o texto nulo caso Carousel ainda não populado ou índice inválido
	return FText();
}

FNavigationReply UWidget_Carousel::NativeOnNavigation(const FGeometry& MyGeometry,
	const FNavigationEvent& InNavigationEvent, const FNavigationReply& InDefaultReply)
{	
	
	// Verifica a direção do input de navegação recebido
	switch (InNavigationEvent.GetNavigationType())
	{
	case EUINavigation::Left:
	case EUINavigation::Right:
		// Redireciona Left/Right para o handler customizado de navegação
		return FNavigationReply::Custom(OnNavigation);
	default:
		// Demais direções usam o comportamento padrão do Unreal
		return InDefaultReply;
	}
}

TSharedPtr<SWidget> UWidget_Carousel::HandleNavigation(const EUINavigation UINavigation)
{
    // Verifica se o input é para a esquerda e aciona o shift com flag de navegação
	if (UINavigation == EUINavigation::Left)
	{
		ShiftInternal(ECarouselDirection::Left, true);
	}
	// Verifica se o input é para a direita e aciona o shift com flag de navegação
	else if (UINavigation == EUINavigation::Right)
	{
		ShiftInternal(ECarouselDirection::Right, true);
	}
	
	// Retorna nullptr para manter o foco neste widget
	return nullptr;
}

void UWidget_Carousel::ShiftLeft()
{
	// Encaminha para a implementação interna do movimento para a esquerda executado por clique
	ShiftInternal(ECarouselDirection::Left, false);
}

void UWidget_Carousel::ShiftRight()
{
	// Encaminha para a implementação interna do movimento para a direita executado por clique
	ShiftInternal(ECarouselDirection::Right, false);
}

TArray<UCommonTextBlock*> UWidget_Carousel::GetCarouselTextBlocks() const
{
	// Array local para guardar provisoriamente os TextBlocks
	TArray<UCommonTextBlock*> TextBlocks;
	// Aborta retornando vazio caso o Switcher ainda não seja válido
	if (!FrontendWidgetCarousel_MyCarousel) return TextBlocks;

	// Obtém a quantidade de filhos e pré-aloca o array para evitar realocações durante o loop
	const int32 ChildCount = FrontendWidgetCarousel_MyCarousel->GetChildrenCount();
	TextBlocks.Reserve(ChildCount);
	
	// Percorre todos os filhos do Switcher por índice para evitar a alocação de GetAllChildren()
	for (int32 i = 0; i < ChildCount; ++i)
	{
		// Tenta converter o Slot em UWidget_CarouselOption
		if (const UWidget_CarouselOption* Option = Cast<UWidget_CarouselOption>(FrontendWidgetCarousel_MyCarousel->GetChildAt(i)))
		{
			// Pega o TextBlock usando a função helper da classe e armazena no Array
			TextBlocks.Add(Option->GetTextBlock());
		}
	}
	
	// Retorna o Array com os Text Blocks
	return TextBlocks;
}

void UWidget_Carousel::ShiftInternal(const ECarouselDirection Direction, const bool bFromNavigation)
{
	// Aborta se o widget estiver desabilitado para interação
	if (!IsInteractionEnabled() || !FrontendWidgetCarousel_MyCarousel) return;
	
	bool bDidMove = false;
	if (Direction == ECarouselDirection::Left)
	{
		FrontendWidgetCarousel_MyCarousel->PreviousItem(bDidMove);
	}
	else
	{
		FrontendWidgetCarousel_MyCarousel->NextItem(bDidMove);
	}
	
	// Só atualiza o estado se o Switcher confirmou que houve movimento
	if (bDidMove)
	{
		// Salva o índice anterior para mantê-lo visível junto com o novo durante a animação
		const int32 PreviousIndex = SelectedIndex;
		
		SelectedIndex = FrontendWidgetCarousel_MyCarousel->GetActiveWidgetIndex();
		
		// Exibe apenas o slot novo e o anterior durante o movimento; os demais ficam ocultos
		UpdateOptionsVisibility(SelectedIndex, PreviousIndex);
		
		// Inicia um timer curto para ocultar o slot anterior assim que a animação terminar
		if (UWorld* World = GetWorld())
		{
			World->GetTimerManager().SetTimer(
				TransitionVisibilityTimerHandle,
				this,
				&ThisClass::CheckTransitionFinished,
				0.05f,
				true
				);
		}
		
		// Dispara o delegate nativo com o índice e a flag de origem
		OnRotatedEvent.Broadcast(SelectedIndex, bFromNavigation);
	}
}

UWidget_CarouselOption* UWidget_Carousel::CreateCarouselOption(const FText& InText) const
{
	// ensure(): se OptionWidgetClass for nulo, registra um erro com callstack no log (sem crashar o Editor como o check()) e retorna nullptr
	if (!ensure(OptionWidgetClass)) return nullptr;
	
	// Instancia o widget de opção usando a classe configurada no Editor
	UWidget_CarouselOption* OptionWidget = CreateWidget<UWidget_CarouselOption>(GetOwningPlayer(), OptionWidgetClass);
	if (OptionWidget)
	{
		// Define o texto exibido neste slot
		OptionWidget->SetOptionText(InText);
	}
		
	// Retorna o widget para ser adicionado ao switcher
	return OptionWidget;
}

void UWidget_Carousel::UpdateOptionsVisibility(int32 PrimaryIndex, int32 SecondaryIndex) const
{
	// Aborta se o widget não for valido
	if (!FrontendWidgetCarousel_MyCarousel) return;

	// Armazena a quantidade de filhos em uma variavel local
	const int32 ChildCount = FrontendWidgetCarousel_MyCarousel->GetChildrenCount();
	
	// Itera sobre todos os filhos
	for (int32 i = 0; i < ChildCount; ++i)
	{
		// Armazena o widget filho no index atual do loop e Verifica se ele é valido
		if (UWidget* ChildWidget = FrontendWidgetCarousel_MyCarousel->GetChildAt(i))
		{
			// O slot só é visivel se for a opção atual (PrimaryIndex) ou a anterior durante uma animação de slide (SecondaryIndex).
			// Fora de transição, SecondaryIndex é INDEX_NONE (-1), então só o PrimaryIndex dá true.
			const bool bShouldBeVisible = (i == PrimaryIndex || i == SecondaryIndex);
			
			// Se true: desenha na tela, mas não intercepta cliques do botão pai.
			// Se false: não desenha na tela, mas mantém o espaço no layout para as setas < e > não mudarem de posição.
			ChildWidget->SetVisibility(bShouldBeVisible ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Hidden);
		}
	}
}

void UWidget_Carousel::CheckTransitionFinished()
{
	// Quando o carrossel não estiver mais em transição, encerra o timer e oculta o slot anterior
	if (!FrontendWidgetCarousel_MyCarousel || !FrontendWidgetCarousel_MyCarousel->IsInTransition())
	{
		if (const UWorld* World = GetWorld())
		{
			World->GetTimerManager().ClearTimer(TransitionVisibilityTimerHandle);
		}
		
		// Mantém visível somente a opção atualmente selecionada
		UpdateOptionsVisibility(SelectedIndex);
	}
}
