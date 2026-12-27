#include "EditorUtilityWidgets/InstancedStaticMeshTools.h"
#include "Actors/InstancedStaticMeshActor.h"
#include "Subsystems/EditorActorSubsystem.h"


void UInstancedStaticMeshUtilityBase::BreakInstancedMesh()
{
	if (GEditor)
	{
		if (auto System = GEditor->GetEditorSubsystem<UEditorActorSubsystem>())
		{
			for (auto& Actor : System->GetSelectedLevelActors())
			{
				if (auto InstancedMesh = Cast<AInstancedStaticMeshActor>(Actor))
				{
					InstancedMesh->BreakOutInstances();
				}
			}
		}
	}
}
