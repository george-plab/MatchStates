// Fill out your copyright notice in the Description page of Project Settings.


#include "MS_GameMode.h"
#include "MS_PlayerController.h"

AMS_GameMode::AMS_GameMode()
{
	bDelayedStart = true;
}



void AMS_GameMode::BeginPlay()
{
	Super::BeginPlay();

	LevelStartingTime = GetWorld()->GetTimeSeconds();
}

void AMS_GameMode::OnMatchStateSet()
{
	Super::OnMatchStateSet();

	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		AMS_PlayerController* PC = Cast<AMS_PlayerController>(*It);
		if (PC)
		{
			PC->OnMatchStateSet(MatchState);
		}


	}
}



void AMS_GameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (MatchState == MatchState::WaitingToStart)
	{
		CountdownTime = WarmupTime - GetWorld()->GetTimeSeconds() + LevelStartingTime;
		if (CountdownTime <= 0.f)
		{
			StartMatch();
		}
	}
}



