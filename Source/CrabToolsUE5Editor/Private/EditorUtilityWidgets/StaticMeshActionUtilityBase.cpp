#include "EditorUtilityWidgets/StaticMeshActionUtilityBase.h"
#include "Actors/InstancedStaticMeshActor.h"
#include "Subsystems/EditorActorSubsystem.h"
#include "Engine/StaticMeshActor.h"

void UStaticMeshActionUtilityBase::ConvertMeshesToInstances(TSubclassOf<AInstancedStaticMeshActor> BaseClass)
{
	if (GEditor)
	{
		if (auto System = GEditor->GetEditorSubsystem<UEditorActorSubsystem>())
		{
			TArray<AStaticMeshActor*> Meshes;
			for (auto& Actor : System->GetSelectedLevelActors())
			{
				if (auto StaticMesh = Cast<AStaticMeshActor>(Actor))
				{
					Meshes.Add(StaticMesh);
				}
			}

			if (Meshes.Num() > 0)
			{
				auto IMeshes = CastChecked<AInstancedStaticMeshActor>(
					System->SpawnActorFromClass(
						AInstancedStaticMeshActor::StaticClass(),
						FVector::ZeroVector));

				IMeshes->SetInstances(Meshes);
			}
		}
	}
}

void UStaticMeshActionUtilityBase::AddMeshToInstance(AInstancedStaticMeshActor* Destination)
{
	if (GEditor)
	{
		if (auto System = GEditor->GetEditorSubsystem<UEditorActorSubsystem>())
		{
			for (auto& Actor : System->GetSelectedLevelActors())
			{
				Destination->AddActorAsInstance(Actor);
			}
		}
	}
}