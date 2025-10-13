// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "MS_HUD.generated.h"


class UUserWidget;
class UPlayerUI;
class UInfoUI;

/**
 * 
 */
UCLASS()
class MATCHSTATES_API AMS_HUD : public AHUD
{
	GENERATED_BODY()


	
public:

	UPROPERTY(EditAnywhere, Category = "Widget | Player UI ")
	TSubclassOf<UPlayerUI> CharacterOverlayClass;
	
	
	UPROPERTY()
	UPlayerUI* CharacterOverlay;
	
	
	

	UPROPERTY(EditAnywhere, Category = "Widget | Announcements")
	TSubclassOf<UInfoUI> InfoClass;

	UPROPERTY()
	UInfoUI* Info;

	//UFUNCTION(BlueprintCallable)
	void AddCharacterOverlay();

	//UFUNCTION(BlueprintCallable)
	void AddInfo();


};
