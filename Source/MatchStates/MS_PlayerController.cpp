// Fill out your copyright notice in the Description page of Project Settings.


#include "MS_PlayerController.h"
#include "MS_GameMode.h"

//HUD 
#include "MS_HUD.h"
#include "MatchStates/Widgets/PlayerUI.h"
#include "MatchStates/Widgets/InfoUI.h"

#include "Engine/World.h"
#include "Net/UnrealNetwork.h"
#include "GameFramework/GameMode.h"
#include "Blueprint/UserWidget.h"

#include "Kismet/GameplayStatics.h"



AMS_PlayerController::AMS_PlayerController()
{

}

void AMS_PlayerController::BeginPlay()
{
	//To Do
	//Call to Poll init

	/*UI_HUD = UI_HUD == nullptr ? Cast<AMS_HUD>(GetHUD()) : UI_HUD;
	if (UI_HUD)
	{
		UI_HUD->AddInfo();
	}*/
	
	Server_CheckMatchState();
}


void AMS_PlayerController::PollInit()
{
	//To do
	// Init values 
	//GM? GM: Cast<AMS_GameMode>(UGameplayStatics::GetGameMode(GetWorld()));
	GM = GM == nullptr ? Cast<AMS_GameMode>(UGameplayStatics::GetGameMode(GetWorld())) : GM;
	WarmupTime = GM->WarmupTime;
	MatchTime = GM->MatchTime;

	//MatchTime = GM->MatchTime;
	//WarmupTime = GM->WarmupTime;

	if (CharacterOverlay == nullptr)
	{
		if (UI_HUD && UI_HUD->CharacterOverlay)
		{
			CharacterOverlay = UI_HUD->CharacterOverlay;
			if (CharacterOverlay)
			{
				//SetHUDHealth(HUDHealth, HUDMaxHealth);
				//SetHUDScore(HUDScore);
				//SetHUDDefeats(HUDDefeats);
			}
		}
	}

}

void AMS_PlayerController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	SetHUDTime();
	//ShouldShowMacthTimer ? SetHUDTime() : SetHUDTime(WarmupTime);
	//ShouldShowWarmupTimer ? SetHUDTime(WarmupTime) : SetHUDTime(MatchTime);
	

	/*if (MatchState == MatchState::WaitingToStart)
	{
		SetHUDTime(WarmupTime);
	}
	if (MatchState == MatchState::InProgress)
	{
		SetHUDTime();
	}*/
	
	
	CheckTimeSync(DeltaTime);
}

void AMS_PlayerController::CheckTimeSync(float DeltaTime)
{
	TimeSyncRunningTime += DeltaTime;
	if (IsLocalController() && TimeSyncRunningTime > TimeSyncFrequency)
	{
		Server_RequestServerTime(GetWorld()->GetTimeSeconds());
		TimeSyncRunningTime = 0.f;
	}
}



void AMS_PlayerController::Server_CheckMatchState_Implementation()
{
	//AMS_GameMode* GameMode = Cast<AMS_GameMode>(UGameplayStatics::GetGameMode(this));	
	GM = GM == nullptr ? Cast<AMS_GameMode>(UGameplayStatics::GetGameMode(this)) : GM;

	if (GM)
	{
		WarmupTime = GM->WarmupTime;
		MatchTime = GM->MatchTime;
		LevelStartingTime = GM->LevelStartingTime;
		MatchState = GM->GetMatchState();
		Client_JoinMidgame(MatchState, WarmupTime, MatchTime, LevelStartingTime);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("GameMode is nullptr at AMS_PlayerController::Server_CheckMatchState"));

	}
}

void AMS_PlayerController::Client_JoinMidgame_Implementation(FName StateOfMatch, float Warmup, float Match, float StartingTime)
{
	WarmupTime = Warmup;
	MatchTime = Match;
	LevelStartingTime = StartingTime;
	MatchState = StateOfMatch;
	OnMatchStateSet(MatchState);
	UI_HUD = UI_HUD == nullptr ? Cast<AMS_HUD>(GetHUD()) : UI_HUD;
	if (UI_HUD && MatchState == MatchState::WaitingToStart)
	{
		UI_HUD->AddInfo();
	}

}

float AMS_PlayerController::GetServerTime()
{
	if (HasAuthority()) return GetWorld()->GetTimeSeconds();
	else return GetWorld()->GetTimeSeconds() + ClientServerDelta;
}



void AMS_PlayerController::ReceivedPlayer()
{
	Super::ReceivedPlayer();
	if (IsLocalController())
	{
		Server_RequestServerTime(GetWorld()->GetTimeSeconds());
	}
}

void AMS_PlayerController::OnMatchStateSet(FName State)
{
	MatchState = State;

	if (MatchState == MatchState::InProgress)
	{
		HandleMatchHasStarted();
	}
	
}

void AMS_PlayerController::OnRep_MatchState()
{

	if (MatchState == MatchState::InProgress)
	{
		HandleMatchHasStarted();
	} 

}

void AMS_PlayerController::HandleMatchHasStarted()
{
	
	UI_HUD = UI_HUD == nullptr ? Cast<AMS_HUD>(GetHUD()) : UI_HUD;
	if (UI_HUD)
	{
		if(!UI_HUD->CharacterOverlay) UI_HUD->AddCharacterOverlay();
		if (UI_HUD->Info)
		{
			UI_HUD->Info->SetVisibility(ESlateVisibility::Hidden);
		}
	}
}


void AMS_PlayerController::SetHUDMatchCountdown(float CountdownTime)
{
	int32 Minutes = FMath::FloorToInt(CountdownTime / 60.f);
	int32 Seconds = CountdownTime - Minutes * 60;

	FString CountdownText = FString::Printf(TEXT("%02d:%02d"), Minutes, Seconds);
	UI_HUD = UI_HUD == nullptr ? Cast<AMS_HUD>(GetHUD()) : UI_HUD;
	if (UI_HUD) {
		if (UI_HUD->CharacterOverlay) {
			UI_HUD->CharacterOverlay->MatchCountdownText->SetText(FText::FromString(CountdownText));
		}
		else {
			UE_LOG(LogTemp, Error, TEXT("UI_HUD->CharacterOverlay is nullptr at AMS_PlayerController::SetHUDMatchCountdown"));
		}
			
	}
		
}

void AMS_PlayerController::SetHUDInfoCountdown(float CountdownTime)
{
	int32 Minutes = FMath::FloorToInt(CountdownTime / 60.f);
	int32 Seconds = CountdownTime - Minutes * 60;

	FString CountdownText = FString::Printf(TEXT("%02d:%02d"), Minutes, Seconds);
	UI_HUD = UI_HUD == nullptr ? Cast<AMS_HUD>(GetHUD()) : UI_HUD;
	if (UI_HUD) {
		if (UI_HUD->Info) {
			UI_HUD->Info->WarmupTime->SetText(FText::FromString(CountdownText));
		}
		else{
			UE_LOG(LogTemp, Error, TEXT("UI_HUD->Info is nullptr at AMS_PlayerController::SetHUDInfoCountdown"));
		}

	}


}



void AMS_PlayerController::SetHUDTime()
{
	//uint32 SecondsLeft = FMath::CeilToInt(MatchTime - GetServerTime());
	float TimeLeft = 0.f;
	if (MatchState == MatchState::WaitingToStart) TimeLeft = WarmupTime - GetServerTime() + LevelStartingTime;
	else if (MatchState == MatchState::InProgress) TimeLeft = WarmupTime + MatchTime - GetServerTime() + LevelStartingTime;

	uint32 SecondsLeft = FMath::CeilToInt(TimeLeft);
	if (CountdownInt != SecondsLeft)
	{
		//SetHUDMatchCountdown(MatchTime - GetServerTime());
		if (MatchState == MatchState::WaitingToStart)
		{
			SetHUDInfoCountdown(TimeLeft);
		}
		if (MatchState == MatchState::InProgress)
		{
			SetHUDMatchCountdown(TimeLeft);
		}

	}
	CountdownInt = SecondsLeft;
}

void AMS_PlayerController::SetHUDTime(float Time)
{
	
	uint32 SecondsLeft = FMath::CeilToInt(Time - GetServerTime());
	if (CountdownInt != SecondsLeft)
	{
		SetHUDMatchCountdown(Time - GetServerTime());
	}

	CountdownInt = SecondsLeft;
}

void AMS_PlayerController::Server_RequestServerTime_Implementation(float TimeOfClientRequest)
{
	float ServerTimeOfReceipt = GetWorld()->GetTimeSeconds();
	Client_ReportServerTime(TimeOfClientRequest, ServerTimeOfReceipt);
}

void AMS_PlayerController::Client_ReportServerTime_Implementation(float TimeOfClientRequest, float TimeServerReceivedClientRequest)
{
	const float RoundTripTime = GetWorld()->GetTimeSeconds() - TimeOfClientRequest;
	const float CurrentServerTime = TimeServerReceivedClientRequest + (0.5f * RoundTripTime);
	ClientServerDelta = CurrentServerTime - GetWorld()->GetTimeSeconds();
}






void AMS_PlayerController::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(AMS_PlayerController, MatchState);
	

}
