// DvoraGames All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "CommonWidgetCarousel.h"
#include "FrontendTypes/FrontendEnumTypes.h"
#include "FrontendCommonWidgetCarousel.generated.h"

/**
 * 
 */
UCLASS()
class FRONTENDUI_API UFrontendCommonWidgetCarousel : public UCommonWidgetCarousel
{
	GENERATED_BODY()
	
public:
	explicit UFrontendCommonWidgetCarousel(const FObjectInitializer& Initializer);
	
	UFUNCTION(BlueprintCallable, Category = "Carousel")
	ECarouselLoopMode GetLoopMode() const { return LoopMode; }
	
	UFUNCTION(BlueprintCallable, Category = "Carousel")
	void SetLoopMode(ECarouselLoopMode NewLoopMode);
	
	UFUNCTION(BlueprintCallable, Category = "Carousel")
	void PreviousItem(bool& bDidMove);
	
	UFUNCTION(BlueprintCallable, Category = "Carousel")
	void NextItem(bool& bDidMove);
	
protected:
	// ----------------------------------------------------------
	// Properties
	// ----------------------------------------------------------
	
	// Modo de loop do Switcher
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Carousel")
	ECarouselLoopMode LoopMode;
	
};
