// DvoraGames All Rights Reserved


#include "Widgets/Components/FrontendCommonWidgetCarousel.h"

UFrontendCommonWidgetCarousel::UFrontendCommonWidgetCarousel(const FObjectInitializer& Initializer)
	: Super(Initializer)
	, LoopMode(ECarouselLoopMode::Wrap)
{
}

void UFrontendCommonWidgetCarousel::SetLoopMode(const ECarouselLoopMode NewLoopMode)
{
	LoopMode = NewLoopMode;
}

void UFrontendCommonWidgetCarousel::PreviousItem(bool& bDidMove)
{
	// Assume que não houve movimento até confirmar
	bDidMove = false;
	
	// Ignora se há apenas 1 slot ou se uma transição já está tocando
	if (Slots.Num() <= 1 || !MyCommonWidgetCarousel.IsValid()) return;
	
	int32 CurIndex = GetActiveWidgetIndex();
	
	// Calcula o índice anterior
	int32 PrevIndex = CurIndex - 1;

	switch (LoopMode)
	{
	case ECarouselLoopMode::Stop:
		// Bloqueia na borda esquerda — não move
		if (PrevIndex < 0) return;
		break;
		
	case ECarouselLoopMode::Wrap:
		// Salta para o último slot ao ultrapassar a borda esquerda
		PrevIndex = PrevIndex < 0 ? Slots.Num() - 1 : PrevIndex;

		break;
		
	case ECarouselLoopMode::Infinite:
		// Rotaciona para a esquerda usando o loop nativo do SWidgetCarousel
		// Nota: SetNextWidget é usado intencionalmente, pois a direção da animação do SWidgetCarousel é invertida
		MyCommonWidgetCarousel->SetNextWidget();
		bDidMove = (GetActiveWidgetIndex() != CurIndex);
		return;
	}
	
	SetActiveWidgetIndex(PrevIndex);
	bDidMove = true;
}

void UFrontendCommonWidgetCarousel::NextItem(bool& bDidMove)
{
	// Assume que não houve movimento até confirmar
	bDidMove = false;
	
	// Ignora se há apenas 1 slot ou se uma transição já está tocando
	if (Slots.Num() <= 1 || !MyCommonWidgetCarousel.IsValid()) return;
	
	// NextItem já iniciou a transição — Pending contém o índice do destino
	int32 CurIndex = GetActiveWidgetIndex();
	
	// Calcula o proximo índice
	int32 NextIndex = CurIndex + 1;
	
	switch (LoopMode)
	{
	case ECarouselLoopMode::Stop:
		// Bloqueia na borda direita — não move
		if (NextIndex >  Slots.Num() - 1) return;
		break;
		
	case ECarouselLoopMode::Wrap:
		// Salta para o primeiro slot ao ultrapassar a borda direita
		NextIndex = NextIndex > Slots.Num() - 1 ? 0 : NextIndex;
		break;
		
	case ECarouselLoopMode::Infinite:
		// Rotaciona para a direita usando o loop nativo do SWidgetCarousel
		// Nota: SetPreviousWidget é usado intencionalmente, pois a direção da animação do SWidgetCarousel é invertida
		MyCommonWidgetCarousel->SetPreviousWidget();
		bDidMove = (GetActiveWidgetIndex() != CurIndex);
		return;
	}
	
	SetActiveWidgetIndex(NextIndex);
	bDidMove = true;
	
}

void UFrontendCommonWidgetCarousel::ResetTransition() const
{
	if (MyCommonWidgetCarousel.IsValid())
	{
		// Limpa qualquer transição em andamento.
		MyCommonWidgetCarousel->ResetTransition();
	}
}

bool UFrontendCommonWidgetCarousel::IsInTransition() const
{
	return MyCommonWidgetCarousel.IsValid() && 
		!FMath::IsNearlyZero(MyCommonWidgetCarousel->GetPrimarySlide(), 0.001f);
}


