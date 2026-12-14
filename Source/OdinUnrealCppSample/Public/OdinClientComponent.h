// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "OdinRoom.h"
#include "OdinClientComponent.generated.h"

class UOdinAudioCapture;
class UOdinDecoder;
class UOdinEncoder;
class UOdinMuteEffect;
class UOdinSynthComponent;
class UInputAction;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class ODINUNREALCPPSAMPLE_API UOdinClientComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UOdinClientComponent();

	/** Sample-only credential. In production, obtain room tokens from a trusted backend instead. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Odin|Authentication")
	FString AccessKey;

	/** Connect using AccessKey. The sample character also calls this automatically after receiving its PlayerId. */
	UFUNCTION(BlueprintCallable, Category = "Odin")
	void ConnectToOdin(FGuid PlayerId);

	/** Stop local and remote audio and leave the room. */
	UFUNCTION(BlueprintCallable, Category = "Odin")
	void DisconnectFromOdin();

	/** Input action that toggles the microphone mute. It must be mapped in an active input mapping context. */
	UPROPERTY(EditAnywhere, BlueprintSetter = SetMuteAction, Category = "Odin|Mute")
	TObjectPtr<UInputAction> MuteAction;

	/** Replace the input action that toggles the microphone mute. */
	UFUNCTION(BlueprintCallable, BlueprintSetter, Category = "Odin|Mute")
	void SetMuteAction(UInputAction* NewAction);

	UFUNCTION(BlueprintCallable, Category = "Odin|Mute")
	void SetMuted(bool bMuted);

	UFUNCTION(BlueprintCallable, Category = "Odin|Mute")
	void ToggleMute() { SetMuted(!bIsMuted); }

	UFUNCTION(BlueprintPure, Category = "Odin|Mute")
	bool IsMuted() const { return bIsMuted; }

protected:
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UFUNCTION()
	void OnRoomJoinSuccessHandler(UOdinRoom* OdinRoom, FOdinJoined Data);

	UFUNCTION()
	void OnPeerJoinedHandler(UOdinRoom* OdinRoom, FOdinPeerJoined PeerData);

	UFUNCTION()
	void OnPeerLeftHandler(UOdinRoom* OdinRoom, FOdinPeerLeft PeerData);

	UFUNCTION()
	void OnRoomErrorHandler(UOdinRoom* OdinRoom, FOdinError Data);

private:
	void CleanupLocalAudio();
	void CleanupPeerAudio(int64 PeerId);
	void BindMuteAction();
	void ApplyMuteState();

	bool bIsMuted = false;
	int32 MuteBindingHandle = INDEX_NONE;

	// The pipeline does not keep custom effects alive.
	UPROPERTY(Transient)
	UOdinMuteEffect* MuteEffect = nullptr;

	UPROPERTY(Transient)
	UOdinRoom* Room = nullptr;

	UPROPERTY(Transient)
	UOdinAudioCapture* Capture = nullptr;

	UPROPERTY(Transient)
	UOdinEncoder* Encoder = nullptr;

	// Keep the decoders alive independently of synth components owned by remote characters.
	UPROPERTY(Transient)
	TMap<int64, UOdinDecoder*> PeerDecoders;

	UPROPERTY(Transient)
	TMap<int64, UOdinSynthComponent*> PeerSynths;
};
