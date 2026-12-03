// DvoraGames All Rights Reserved

#pragma once

#include "CoreMinimal.h"
#include "ListDataObject_String.h"
#include "ListDataObject_StringCarousel.generated.h"

/**
* UListDataObject_Carousel
*
* DataObject para opções de menu do tipo Carrossel.
* Permite navegar ciclicamente (anterior/próximo) entre uma lista de opções pré-definidas.
* Separa o valor interno (FString) do texto traduzível exibido ao jogador (FText).
*/
UCLASS()
class FRONTENDUI_API UListDataObject_StringCarousel : public UListDataObject_String
{
	GENERATED_BODY()
	
public:
	//** ----------------------------------
	//** Base
	//** ----------------------------------
	
	// Atualiza o valor selecionado a partir de um texto - chamado pelo componente visual Carousel.
	void OnCarouselInitiatedValueChange(int32 InNewSelectedIndex);
	
};

/**
* UListDataObject_BoolCarousel
*
* DataObject para opções booleanas exibidas como carrossel.
* Mantém dois estados fixos ("true" e "false").
* Separa o valor interno (FString) do texto traduzível exibido ao jogador (FText).
*/
UCLASS()
class FRONTENDUI_API UListDataObject_BoolCarousel : public UListDataObject_StringCarousel
{
		GENERATED_BODY()
	
public:
	//** ----------------------------------
	//** Base
	//** ----------------------------------
	
	// Sobrescreve os textos exibidos para os estados booleanos.
	void OverrideBoolDisplayTexts(const FText& InNewTrueDisplayText, const FText& InNewFalseDisplayText);
	
	// Define o valor booleano padrão da opção.
	void SetBoolDefaultValue(const bool Value);
	
protected:
	//** ----------------------------------
	//** Base
	//** ----------------------------------
	
	//~ Begin UListDataObject_Base Interface
	// Inicializa os valores booleanos antes da inicialização da classe base.
	virtual void OnDataObjectInitialized() override;
	//~ End UListDataObject_Base Interface
	
private:
    // Inicializa as opções internas do carrossel booleano.
	void TryInitBoolValues();
	
    // Valor interno usado para representar false.
	const FString FalseString = TEXT("false");
	
	// Valor interno usado para representar true.
	const FString TrueString = TEXT("true");
	
    // Texto padrão exibido para o estado false.
	FText FalseDisplayText = FText::FromString(TEXT("Off"));
	
	// Texto padrão exibido para o estado true.
	FText TrueDisplayText = FText::FromString(TEXT("On"));
};

/**
* UListDataObject_StringEnumCarousel
*
* DataObject para opções de carrossel baseadas em UEnum.
* Converte valores de enumeração para FString internamente, permitindo
* integrá-los ao fluxo padrão de opções de texto e persistência via Reflection.
*/
UCLASS()
class FRONTENDUI_API UListDataObject_StringEnumCarousel : public UListDataObject_StringCarousel
{
	GENERATED_BODY()
	
public:
	//** ----------------------------------
	//** Base
	//** ----------------------------------

	// Registra uma opção de enumeração associando seu nome interno ao texto exibido na UI.
	template<typename EnumType>
	void AddEnumOption(EnumType InEnumOption, const FText& InDisplayText)
	{
		// Obtém os metadados de Reflection do enum informado.
		const UEnum* StaticEnumOption = StaticEnum<EnumType>();
		check(StaticEnumOption);
		
		// Converte o valor do enum para sua representação em string (suporta enum e enum class).
		const FString ConvertedEnumString = StaticEnumOption->GetNameStringByValue(static_cast<int64>(InEnumOption));
		
		// Adiciona a opção dinâmica usando a string convertida e o texto traduzível.
		AddDynamicOption(ConvertedEnumString, InDisplayText);
	}
	
	// Retorna o valor atualmente selecionado convertido de volta para o tipo EnumType.
	template<typename EnumType>
	EnumType GetCurrentValueAsEnum() const
	{
		// Obtém os metadados de Reflection do enum informado.
		const UEnum* StaticEnumOption = StaticEnum<EnumType>();
		check(StaticEnumOption);
		
		// Converte a string atual para o valor int64 do enum e faz o cast seguro para EnumType.
		return static_cast<EnumType>(StaticEnumOption->GetValueByNameString(GetCurrentStringValue()));
	}
	
	// Define o valor padrão da opção a partir de um valor de enumeração.
	template<typename EnumType>
	void SetDefaultValueFromEnumOption(EnumType InEnumOption)
	{
		// Obtém os metadados de Reflection do enum informado.
		const UEnum* StaticEnumOption = StaticEnum<EnumType>();
		check(StaticEnumOption);
		
		// Converte o valor padrão do enum para string (suporta enum e enum class).
		const FString ConvertedEnumString = StaticEnumOption->GetNameStringByValue(static_cast<int64>(InEnumOption));
		
		// Registra a string convertida como valor padrão na classe base.
		SetDefaultValueFromString(ConvertedEnumString);
	}
};
