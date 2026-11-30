#pragma once

#include "CoreMinimal.h"
#include "LevelSequencePlayer.h"
#include "SequencerStruct.generated.h"

UENUM(meta=(BitFlags, UseEnumValuesAsMaskValuesInEditor = "true"))
enum class ESequenceActionType
{
	STOP = 0 << 1 UMETA(DisplayName = "Stop"),
	PLAY = 0 << 2 UMETA(DisplayName = "Play"),
	PAUSE = 0 << 3 UMETA(DisplayName = "Pause"),
	PLAY_FROM_START = 0 << 4 UMETA(DisplayName = "Play from Start"),
	TIME_STEP = 0 << 5 UMETA(DisplayName = "Time Step"),
};

USTRUCT(BlueprintType)
struct FSequencerAction
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Sequencer", meta=(BitMask, BitMaskEnum="/Script/CrabToolsUE5.ESequenceActionType"))
	int32 Action = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Sequencer")
	FMovieSceneSequencePlaybackParams TimeStep;

public:

	void Clear();
	void AddAction(ESequenceActionType AddedAction);
	void RemoveAction(ESequenceActionType RemovedAction);
};

UCLASS()
class USequencerBlueprintHelpers : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:

	UFUNCTION(BlueprintCallable, Category="Sequencer")
	static void ApplyAction(ULevelSequencePlayer* Player, const FSequencerAction& Action);

};