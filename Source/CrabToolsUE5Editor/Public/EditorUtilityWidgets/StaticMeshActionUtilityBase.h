#pragma once

#include "CoreMinimal.h"
#include "ActorActionUtility.h"
#include "Actors/InstancedStaticMeshActor.h"
#include "StaticMeshActionUtilityBase.generated.h"

/**
 * 
 */
UCLASS(Blueprintable)
class CRABTOOLSUE5EDITOR_API UStaticMeshActionUtilityBase : public UActorActionUtility
{
	GENERATED_BODY()
	

protected:

	UFUNCTION(BlueprintCallable, CallInEditor, Category="MeshConversion", meta=(BaseClass="InstancedStaticMeshActor"))
	void ConvertMeshesToInstances(TSubclassOf<AInstancedStaticMeshActor> BaseClass);

	UFUNCTION(BlueprintCallable, CallInEditor, Category = "MeshConversion")
	void AddMeshToInstance(AInstancedStaticMeshActor* Destination);
};
