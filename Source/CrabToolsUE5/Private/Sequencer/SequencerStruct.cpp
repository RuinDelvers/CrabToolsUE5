#include "Sequencer/SequencerStruct.h"

void FSequencerAction::Clear()
{
	this->Action = 0;
	this->TimeStep = FMovieSceneSequencePlaybackParams();
}

void FSequencerAction::AddAction(ESequenceActionType AddedAction)
{
	this->Action |= static_cast<int32>(AddedAction);
}

void FSequencerAction::RemoveAction(ESequenceActionType RemovedAction)
{
	this->Action &= ~static_cast<int32>(RemovedAction);
}


void USequencerBlueprintHelpers::ApplyAction(ULevelSequencePlayer* Player, const FSequencerAction& Action)
{
	if (!Player) { return; }

	if (Action.Action & static_cast<int32>(ESequenceActionType::PAUSE))
	{
		Player->Pause();
	}
	
	if (Action.Action & static_cast<int32>(ESequenceActionType::PLAY))
	{
		Player->Play();
	}

	if (Action.Action & static_cast<int32>(ESequenceActionType::STOP))
	{
		Player->Stop();
	}

	if (Action.Action & static_cast<int32>(ESequenceActionType::PLAY_FROM_START))
	{
		Player->Stop();
		Player->Play();
	}

	if (Action.Action & static_cast<int32>(ESequenceActionType::TIME_STEP))
	{
		Player->SetPlaybackPosition(Action.TimeStep);
	}
}