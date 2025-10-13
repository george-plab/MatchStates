// Fill out your copyright notice in the Description page of Project Settings.


#include "MS_HUD.h"
#include "MatchStates/Widgets/PlayerUI.h"
#include "MatchStates/Widgets/InfoUI.h"

#include "GameFramework/PlayerController.h"


#include "Blueprint/UserWidget.h"






void AMS_HUD::AddCharacterOverlay()
{
	APlayerController* PC = GetOwningPlayerController();
	if (PC && CharacterOverlayClass)
	{
		CharacterOverlay = CreateWidget<UPlayerUI>(PC, CharacterOverlayClass);
		CharacterOverlay->AddToViewport();
	}
}

void AMS_HUD::AddInfo()
{
	APlayerController* PC = GetOwningPlayerController();
	if (PC && InfoClass)
	{
		Info = CreateWidget<UInfoUI>(PC, InfoClass);
		Info->AddToViewport();
	}
}
