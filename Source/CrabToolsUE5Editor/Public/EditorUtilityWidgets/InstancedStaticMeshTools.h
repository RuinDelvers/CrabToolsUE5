#pragma once

#include "CoreMinimal.h"
#include "ActorActionUtility.h"
#include "InstancedStaticMeshTools.generated.h"

/**
 * 
 */
UCLASS(Blueprintable)
class CRABTOOLSUE5EDITOR_API UInstancedStaticMeshUtilityBase : public UActorActionUtility
{
	GENERATED_BODY()
	
public:

protected:

	UFUNCTION(BlueprintCallable, CallInEditor, Category = "MeshConversion")
	void BreakInstancedMesh();
};
