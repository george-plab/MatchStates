// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "MS_PlayerController.generated.h"

class UUserWidget;
class AMS_HUD;
class AMS_GameMode;
class UPlayerUI;
class UInfoUI;

/**
 * 
 */
UCLASS()
class MATCHSTATES_API AMS_PlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	AMS_PlayerController();

	virtual void Tick(float DeltaTime) override;


	virtual float GetServerTime(); // Synced with server world clock
	virtual void ReceivedPlayer() override; // Sync with server clock as soon as possible
	void OnMatchStateSet(FName State);

	
protected:
	virtual void BeginPlay() override;
	
	/**Set HUD countdown while match*/
	void SetHUDMatchCountdown(float CountdownTime);
	/**Set HUD countdown WaitingToStart Match (and after match with cooldown) */
	void SetHUDInfoCountdown(float CountdownTime);

	void SetHUDTime();
	void SetHUDTime(float Time);
	void PollInit();
	

	// Requests the current server time, passing in the client's time when the request was sent
	UFUNCTION(Server, Reliable)
	void Server_RequestServerTime(float TimeOfClientRequest);

	// Reports the current server time to the client in response to ServerRequestServerTime
	UFUNCTION(Client, Reliable)
	void Client_ReportServerTime(float TimeOfClientRequest, float TimeServerReceivedClientRequest);

	
	float ClientServerDelta = 0.f; // difference between client and server time

	UPROPERTY(EditAnywhere, Category = Time)
	float TimeSyncFrequency = 5.f;

	float TimeSyncRunningTime = 0.f;
	
	void CheckTimeSync(float DeltaTime);
	
	UFUNCTION(Server, Reliable)
	void Server_CheckMatchState();

	UFUNCTION(Client, Reliable)
	void Client_JoinMidgame(FName StateOfMatch, float Warmup, float Match, float StartingTime);

private:
	
	float LevelStartingTime = 0.f;
	float MatchTime = 0.f;//120.f;
	float WarmupTime = 0.f;//10.f;
	
	uint32 CountdownInt = 0;
	
	//UPROPERTY(Replicated)
	//FString CountdownText;




public:

	/*UFUNCTION(BlueprintPure)
	FORCEINLINE FString GetCountdownText() { return CountdownText; }*/


	UPROPERTY(ReplicatedUsing = OnRep_MatchState)
	FName MatchState;

	UFUNCTION(BlueprintCallable)
	void OnRep_MatchState();

	UPROPERTY()
	UPlayerUI* CharacterOverlay;

	UPROPERTY()
	UInfoUI* Info;

	bool bInitializeCharacterOverlay = false;

	void HandleMatchHasStarted();

private:

	UPROPERTY()
	AMS_HUD* UI_HUD;

	UPROPERTY()
	AMS_GameMode* GM;




public:

	UFUNCTION(BlueprintPure)
	FName GetMatchState() { return MatchState; }

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	

};
