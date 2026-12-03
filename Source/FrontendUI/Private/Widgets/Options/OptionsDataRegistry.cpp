// DvoraGames All Rights Reserved


#include "Widgets/Options/OptionsDataRegistry.h"

#include "FrontendNamespacesHelper.h"
#include "FrontendSettings/FrontendGameUserSettings.h"
#include "Internationalization/Culture.h"
#include "Widgets/Options/OptionsDataInteractionHelper.h"
#include "Widgets/Options/DataObjects/ListDataObject_Category.h"
#include "Widgets/Options/DataObjects/ListDataObject_Scalar.h"
#include "Widgets/Options/DataObjects/ListDataObject_StringCarousel.h"
#include "Widgets/Options/DataObjects/ListDataObject_StringRotator.h"
#include "Widgets/Options/DataObjects/ListDataObject_SubCategory.h"
#include "Widgets/Options/DataObjects/ListDataObject_TabCollection.h"

using namespace FFrontendLocHelper;
using namespace FFrontendFormatCase;

// Macro para facilitar a criação e vinculação do Helper de Reflection (Getter/Setter).
/* Pega o nome da função alvo no GameUserSettings (ex: "GetCurrentGameDifficulty"), 
converte para FString e inicializa o Helper inteligente. */
#define  MAKE_OPTIONS_DATA_CONTROL(SetterOrGetterFuncName) \
	MakeShared<FOptionsDataInteractionHelper>(GET_FUNCTION_NAME_STRING_CHECKED(UFrontendGameUserSettings, SetterOrGetterFuncName))

void UOptionsDataRegistry::InitOptionsDataRegistry(ULocalPlayer* OwningLocalPlayer)
{    
	// Inicializa todas as abas em sequência
	InitGamePlayCollectionTab();
	InitAudioCollectionTab();
	InitVideoCollectionTab();
	InitControlCollectionTab();
}

TArray<UListDataObject_Base*> UOptionsDataRegistry::
GetListSourceItemBySelectedTabID(const FName InSelectedTabID) const
{
	// Busca no array a aba cujo DataID corresponde ao TabID solicitado
	UListDataObject_TabCollection* const* FoundTabCollectionPtr = RegisteredOptionsTabCollections.FindByPredicate(
		[InSelectedTabID](const UListDataObject_TabCollection* AvailableTabCollection)->bool
		{
			// Retorna true quando o DataID da aba for igual ao TabID buscado
			return AvailableTabCollection->GetDataID() == InSelectedTabID;
		}
		);
	
	// Garante que o TabID é válido - crasha com mensagem de erro se não encontrar
	checkf(FoundTabCollectionPtr, TEXT("No valid Tab found under the ID %s"), *InSelectedTabID.ToString())
	
	// Obtém a aba encontrada.
	const UListDataObject_TabCollection* FoundTabCollection = *FoundTabCollectionPtr;
	
	// Armazena todos os itens da aba.
	TArray<UListDataObject_Base*> AllChildListItems;
	
	// Percorre os itens filhos da aba.
	for (UListDataObject_Base* ChildListData : FoundTabCollection->GetAllChildListData())
	{
		// Ignora itens inválidos.
		if (!ChildListData) continue;
		
		// Adiciona o item atual ao resultado.
		AllChildListItems.Add(ChildListData);
		
		// Busca os filhos do item recursivamente.
		if (ChildListData->HasAnyChildListData())
		{
			FindChildren(ChildListData, AllChildListItems);
		}
	}

	// Retorna todos os itens encontrados.
	return AllChildListItems;
}

TArray<UListDataObject_Base*> UOptionsDataRegistry::GetTreeRootItemsBySelectedTabID(const FName InSelectedTabID) const
{	
	// Busca no array a aba cujo DataID corresponde ao TabID solicitado
	UListDataObject_TabCollection* const* FoundTabCollectionPtr = RegisteredOptionsTabCollections.FindByPredicate(
		[InSelectedTabID](const UListDataObject_TabCollection* AvailableTabCollection)->bool
		{
			// Retorna true quando o DataID da aba for igual ao TabID buscado
			return AvailableTabCollection->GetDataID() == InSelectedTabID;
		}
	);
	
	checkf(FoundTabCollectionPtr, TEXT("No valid Tab found under the ID %s"), *InSelectedTabID.ToString());

	// Obtém a aba encontrada.
	const UListDataObject_TabCollection* FoundTabCollection = *FoundTabCollectionPtr;

	// Armazena os itens raiz da aba.
	TArray<UListDataObject_Base*> RootItems;

	// Percorre os filhos diretos da aba.
	for (UListDataObject_Base* ChildListData : FoundTabCollection->GetAllChildListData())
	{
		// Ignora itens inválidos.
		if (!ChildListData) continue;
		
		// Adiciona o item raiz ao resultado.
		RootItems.Add(ChildListData);
	}

	// Retorna os itens raiz encontrados.
	return RootItems;
}

void UOptionsDataRegistry::FindChildren(UListDataObject_Base* InParentData,
                                                        TArray<UListDataObject_Base*>& OutFoundChildListData)
{
	// Aborta se o item pai for inválido ou não tiver filhos.
	if (!InParentData || !InParentData->HasAnyChildListData()) return ;
	
	// Percorre os filhos do item pai.
	for (UListDataObject_Base* Child : InParentData->GetAllChildListData())
	{
		// Ignora filhos inválidos.
		if (!Child) continue;
		
		// Adiciona o filho ao resultado.
		OutFoundChildListData.Add(Child);
		
		// Continua a busca nos próximos níveis.
		if (Child->HasAnyChildListData())
		{
			FindChildren(Child, OutFoundChildListData);
		}
	} 
}

// Cria aba "Gameplay"
void UOptionsDataRegistry::InitGamePlayCollectionTab()
{
	// Cria a instância da "aba" Gameplay como uma coleção - ela agrupa várias opções/entradas.
	UListDataObject_TabCollection* GameplayTabCollection = NewObject<UListDataObject_TabCollection>();
	
    // Identificação interna da aba (usado para seleção/busca)
	GameplayTabCollection->SetDataID(FName("GameplayTabCollection"));
	
    // Nome exibido no botão/rotulo da aba
	GameplayTabCollection->SetDataDisplayName(GetTableTextByKey("Menus.Options.Gameplay"));
	
	// Cria o Helper da opção de dificuldade, liga o DataObject da UI ao getter GetCurrentGameDifficulty do GameUserSettings via Reflection
	/** Substituido pelo macro ... para ter menos repetição e deixar a manutenção facil **/
	/*
	 *TSharedPtr<FOptionsDataInteractionHelper> ConstructedHelper = 
		MakeShared<FOptionsDataInteractionHelper>(GET_FUNCTION_NAME_CHECKED(UFrontendGameUserSettings, GetCurrentGameDifficulty).ToString());
	*/
	
	
	/*** Game Difficulty Option ***/
	{
		// Cria a opção de dificuldade do tipo carrossel (várias opções navegáveis)
		UListDataObject_StringCarousel* GameDifficulty = NewObject<UListDataObject_StringCarousel>();
		
		// Define o ID do DataObject Difficulty
		GameDifficulty->SetDataID(FName("GameDifficulty"));
		
		// Aplica o nome de exibição da Opção Difficulty usando o Helper que pega a Key da String Table
		GameDifficulty->SetDataDisplayName(GetTableTextByKey("Menus.Options.Gameplay.Difficulty"));
		
		const FText OptEasy = GetTableTextByKey("Menus.Options.Gameplay.Difficulty.OptEasy");
		const FText OptNormal = GetTableTextByKey("Menus.Options.Gameplay.Difficulty.OptNormal");
		const FText OptHard = GetTableTextByKey("Menus.Options.Gameplay.Difficulty.OptHard");
		const FText OptExpert = GetTableTextByKey("Menus.Options.Gameplay.Difficulty.OptExpert");
		
		// Aplica a descrição da opção Difficulty usando o Helper que pega a Key da String Table
		GameDifficulty->SetDescriptionRichText(FText::Format(GetTableTextByKey("Menus.Options.Gameplay.DifficultyDesc"), 
			OptEasy, OptNormal, OptHard, OptExpert));
		
		// Registra opções dinâmicas do carrossel (valor interno + texto exibido)
		GameDifficulty->AddDynamicOption(TEXT("Easy"), OptEasy);
		GameDifficulty->AddDynamicOption( TEXT("Normal"), OptNormal);
		GameDifficulty->AddDynamicOption(TEXT("Hard"), OptHard);
		GameDifficulty->AddDynamicOption(TEXT("Expert"), OptExpert);
		
		// Define "Normal" como a opção padrão
		GameDifficulty->SetDefaultValueFromString(TEXT("Normal"));
		
		// Liga o DataObject da UI aos Getters/Setters do GameUserSettings via Reflection (usando a Macro)
		GameDifficulty->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetCurrentGameDifficulty));
		GameDifficulty->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetCurrentGameDifficulty));
		
		// Define que se alterar a dificuldade, o jogo deve aplicar a config imediatamente
		GameDifficulty->SetShouldApplySettingsImmediately(true);

		// Adiciona a opção dentro da aba Gameplay
		GameplayTabCollection->AddChildListData(GameDifficulty);
	}
	
	/*** Game Language Option ***/
	{
		// Cria a opção de idioma do tipo carrossel (várias opções navegáveis)
		UListDataObject_StringCarousel* GameLanguage = NewObject<UListDataObject_StringCarousel>();
		
		// Define o ID do DataObject Language
		GameLanguage->SetDataID(FName("GameLanguage"));
		
		// Aplica o nome de exibição da Opção Language usando o Helper que pega a Key da String Table
		GameLanguage->SetDataDisplayName(GetTableTextByKey("Menus.Options.Gameplay.Language"));
		
		// Aplica a descrição da opção Language usando o Helper que pega a Key da String Table
		GameLanguage->SetDescriptionRichText(GetTableTextByKey("Menus.Options.Gameplay.LanguageDesc"));
		
		// Array para armazenar os codigos dos idiomas disponiveis no jogo.
		// Ex: ["en", "pt-BR", "es"] — apenas os que têm arquivos ".locres" válidos.
		TArray<FString> LocalizedCodes = 
			FTextLocalizationManager::Get().GetLocalizedCultureNames(ELocalizationLoadFlags::Game);
		
		// Percorre o Array
		for (const FString& Code : LocalizedCodes)
		{
			// Obtém o objeto de cultura para acessar o nome nativo do idioma.
			TSharedPtr<FCulture> Culture = FInternationalization::Get().GetCulture(Code);
			
			// Ignora culturas inválidas.
			if (!Culture.IsValid()) continue;
			
			// Usa o nome nativo do idioma convertendo a 1 letra em maiuscula e como texto a ser exibido no carrossel
			FText NativeName = FText::FromString(UpperFirst(Culture->GetNativeName()));
			
			// Adiciona a opção ao Rotator da Entry
			GameLanguage->AddDynamicOption(Code, NativeName);
		}

		// Código de idioma padrão usado como fallback
		const FString DefaultLanguageCode = "en";
		
		// Código de idioma configurado no sistema operacional do jogador
		const FString OSLanguageCode = FInternationalization::Get().GetDefaultLanguage()->GetName();
		
		// Define o padrão: usa o idioma do OS se suportado, caso contrário cai no fallback "en"
		GameLanguage->SetDefaultValueFromString(LocalizedCodes.Contains(OSLanguageCode) ? OSLanguageCode : DefaultLanguageCode);
		
		// Liga o DataObject da UI aos Getters/Setters do GameUserSettings via Reflection (usando a Macro)
		GameLanguage->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetCurrentGameLanguage));
		GameLanguage->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetCurrentGameLanguage));
		
		// Define que se alterar a dificuldade, o jogo deve aplicar a config imediatamente
		GameLanguage->SetShouldApplySettingsImmediately(true);
		
		// Adiciona a opção dentro da aba Gameplay
		GameplayTabCollection->AddChildListData(GameLanguage);
	}
	
	// Adiciona essa aba no CATÁLOGO CENTRAL para OptionsScreen encontrar depois
	RegisteredOptionsTabCollections.Add(GameplayTabCollection);
}

// Cria aba "Audio"
void UOptionsDataRegistry::InitAudioCollectionTab()
{
	UListDataObject_TabCollection* AudioTabCollection = NewObject<UListDataObject_TabCollection>();
	AudioTabCollection->SetDataID(FName("AudioTabCollection"));
	AudioTabCollection->SetDataDisplayName(GetTableTextByKey("Menus.Options.Audio"));
	
	/*** Volume Category ***/
	{
		UListDataObject_Category* VolumeCategory = NewObject<UListDataObject_Category>();
		
		VolumeCategory->SetDataID(FName("VolumeCategoryCollection"));
		VolumeCategory->SetDataDisplayName(GetTableTextByKey("Menus.Options.Audio.Volume"));
		
		AudioTabCollection->AddChildListData(VolumeCategory);
		
		// Master Volume Entry
		{
			UListDataObject_Scalar* MasterVolume = NewObject<UListDataObject_Scalar>();
			MasterVolume->SetDataID(FName("MasterVolume"));
			MasterVolume->SetDataDisplayName(GetTableTextByKey("Menus.Options.Audio.Volume.Master"));
			MasterVolume->SetDescriptionRichText(GetTableTextByKey("Menus.Options.Audio.Volume.MasterDesc"));
			
			MasterVolume->SetDisplayValueRange(TRange<float>(0.f, 1.f));
			MasterVolume->SetOutputValueRange(TRange<float>(0.f, 1.f));
			MasterVolume->SetSliderStepSize(.05f);
			
			MasterVolume->SetDefaultValueFromString(LexToString(0.5f));
			
			MasterVolume->SetDisplayNumericType(ECommonNumericType::Percentage);
			MasterVolume->SetNumberFormattingOptions(UListDataObject_Scalar::NoDecimal());
			
			MasterVolume->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetCurrentMasterVolume));
			MasterVolume->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetMasterVolume));
			
			MasterVolume->SetShouldApplySettingsImmediately(true);
			
			MasterVolume->SetToggleActionType(EToggleActionType::Mute);
			
			VolumeCategory->AddChildListData(MasterVolume);
		}
		
		// Music Volume Entry
		{
			UListDataObject_Scalar* MusicVolume = NewObject<UListDataObject_Scalar>();
			MusicVolume->SetDataID(FName("MusicVolume"));
			MusicVolume->SetDataDisplayName(GetTableTextByKey("Menus.Options.Audio.Volume.Music"));
			MusicVolume->SetDescriptionRichText(GetTableTextByKey("Menus.Options.Audio.Volume.MusicDesc"));
			
			MusicVolume->SetDisplayValueRange(TRange<float>(0.f, 1.f));
			MusicVolume->SetOutputValueRange(TRange<float>(0.f, 1.f));
			MusicVolume->SetSliderStepSize(.05f);
			
			MusicVolume->SetDefaultValueFromString(LexToString(.5f));
			
			MusicVolume->SetDisplayNumericType(ECommonNumericType::Percentage);
			MusicVolume->SetNumberFormattingOptions(UListDataObject_Scalar::NoDecimal());
			
			MusicVolume->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetCurrentMusicVolume));
			MusicVolume->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetCurrentMusicVolume));
			
			MusicVolume->SetShouldApplySettingsImmediately(true);
			
			MusicVolume->SetToggleActionType(EToggleActionType::Mute);
			
			VolumeCategory->AddChildListData(MusicVolume);
		}
		
		// SFX Volume Entry
		{
			UListDataObject_Scalar* SFXVolume = NewObject<UListDataObject_Scalar>();
			SFXVolume->SetDataID(FName("SFXVolume"));
			SFXVolume->SetDataDisplayName(GetTableTextByKey("Menus.Options.Audio.Volume.SFX"));
			SFXVolume->SetDescriptionRichText(GetTableTextByKey("Menus.Options.Audio.Volume.SFXDesc"));
			
			SFXVolume->SetDisplayValueRange(TRange<float>(0.f, 1.f));
			SFXVolume->SetOutputValueRange(TRange<float>(0.f, 1.f));
			SFXVolume->SetSliderStepSize(.05f);
			
			SFXVolume->SetDefaultValueFromString(LexToString(.5f));
			
			SFXVolume->SetDisplayNumericType(ECommonNumericType::Percentage);
			SFXVolume->SetNumberFormattingOptions(UListDataObject_Scalar::NoDecimal());
			
			SFXVolume->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetCurrentSFXVolume));
			SFXVolume->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetCurrentSFXVolume));
			
			SFXVolume->SetShouldApplySettingsImmediately(true);
			
			SFXVolume->SetToggleActionType(EToggleActionType::Mute);
			
			VolumeCategory->AddChildListData(SFXVolume);
		}		
	}
	
	/*** Sound Category ***/
	{
		UListDataObject_Category* SoundCategory = NewObject<UListDataObject_Category>();
		SoundCategory->SetDataID(FName("SoundCategoryCollection"));
		SoundCategory->SetDataDisplayName(FText::FromString(TEXT("Sound")));
		
		AudioTabCollection->AddChildListData(SoundCategory);
		
		// Audio Quality Entry
		{
			UListDataObject_StringCarousel* AudioMode = NewObject<UListDataObject_StringCarousel>();
			AudioMode->SetDataID(FName("AudioMode"));
			AudioMode->SetDataDisplayName(GetTableTextByKey("Menus.Options.Audio.Sound.AudioMode"));
			
			const FText OptDefault = GetTableTextByKey("Menus.Options.Audio.Sound.AudioMode.OptDefault");
			const FText OptHeadphones = GetTableTextByKey("Menus.Options.Audio.Sound.AudioMode.OptHeadphones");
			const FText OptHomeTheater = GetTableTextByKey("Menus.Options.Audio.Sound.AudioMode.OptHomeTheater");
			const FText OptNightMode = GetTableTextByKey("Menus.Options.Audio.Sound.AudioMode.OptNightMode");
			
			AudioMode->SetDescriptionRichText(FText::Format(GetTableTextByKey("Menus.Options.Audio.Sound.AudioModeDesc"),
				OptDefault, OptHeadphones, OptHomeTheater, OptNightMode));
			
			AudioMode->AddDynamicOption(TEXT("Default"), OptDefault);
			AudioMode->AddDynamicOption(TEXT("Headphones"), OptHeadphones);
			AudioMode->AddDynamicOption(TEXT("Home Theater"), OptHomeTheater);
			AudioMode->AddDynamicOption(TEXT("Night Mode"), OptNightMode);
			
			AudioMode->SetDefaultValueFromString("Default");
				
			SoundCategory->AddChildListData(AudioMode);
		}
	}
	
	RegisteredOptionsTabCollections.Add(AudioTabCollection);
}

// Cria aba "Video"
void UOptionsDataRegistry::InitVideoCollectionTab()
{
	UListDataObject_TabCollection* VideoTabCollection = NewObject<UListDataObject_TabCollection>();
	VideoTabCollection->SetDataID(FName("VideoTabCollection"));
	VideoTabCollection->SetDataDisplayName(GetTableTextByKey("Menus.Options.Video"));
	
	/*** Display Category ***/
	{
		UListDataObject_Category* DisplayCategory = NewObject<UListDataObject_Category>();
		DisplayCategory->SetDataID(FName("DisplayCategory"));
		DisplayCategory->SetDataDisplayName(FText::FromString(TEXT("Display")));
		
		VideoTabCollection->AddChildListData(DisplayCategory);
		
		/*** Window Mode Option ***/
		{
			UListDataObject_StringEnumCarousel* WindowMode = NewObject<UListDataObject_StringEnumCarousel>();
			WindowMode->SetDataID(FName("WindowMode"));
			WindowMode->SetDataDisplayName(FText::FromString(TEXT("Window Mode")));
			WindowMode->SetDescriptionRichText(FText::FromString(TEXT("Window Mode Description")));
		
			WindowMode->AddEnumOption(EWindowMode::Fullscreen, FText::FromString(TEXT("Fullscreen")));
			WindowMode->AddEnumOption(EWindowMode::WindowedFullscreen, FText::FromString(TEXT("Borderless Window")));
			WindowMode->AddEnumOption(EWindowMode::Windowed, FText::FromString(TEXT("Windowed")));
		
			WindowMode->SetDefaultValueFromEnumOption(EWindowMode::WindowedFullscreen);
		
			WindowMode->SetDataDynamicGetter(MAKE_OPTIONS_DATA_CONTROL(GetFullscreenMode));
			WindowMode->SetDataDynamicSetter(MAKE_OPTIONS_DATA_CONTROL(SetFullscreenMode));
		
			WindowMode->SetShouldApplySettingsImmediately(true);
		
			DisplayCategory->AddChildListData(WindowMode);
		}
	}
	
	RegisteredOptionsTabCollections.Add(VideoTabCollection);
}

// Cria aba "Control"
void UOptionsDataRegistry::InitControlCollectionTab()
{
	UListDataObject_TabCollection* ControlTabCollection = NewObject<UListDataObject_TabCollection>();
	ControlTabCollection->SetDataID(FName("ControlTabCollection"));
	ControlTabCollection->SetDataDisplayName(GetTableTextByKey("Menus.Options.Controls"));
	
	RegisteredOptionsTabCollections.Add(ControlTabCollection);
}
