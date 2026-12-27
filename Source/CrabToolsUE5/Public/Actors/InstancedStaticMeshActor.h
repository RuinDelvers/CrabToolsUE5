#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "UObject/WeakObjectPtrTemplates.h"
#include "InstancedStaticMeshActor.generated.h"

USTRUCT(BlueprintType)
struct FInstanceArrayOperation
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category="Array")
	FTransform Transform;

	UPROPERTY(EditAnywhere, Category = "Array")
	bool bAddRandomness = false;

	UPROPERTY(EditAnywhere, Category = "Array", meta=(EditCondition="bAddRandomness", EditConditionHides))
	FTransform MinTransform;

	UPROPERTY(EditAnywhere, Category = "Array", meta = (EditCondition = "bAddRandomness", EditConditionHides))
	FTransform MaxTransform;

	UPROPERTY(EditAnywhere, Category = "Array")
	int Amount = 1;
};

UCLASS(Blueprintable, meta=(PrioritizeCategories="DoorActor"))
class CRABTOOLSUE5_API AInstancedStaticMeshActor : public AActor
{
	GENERATED_BODY()

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "InstancedStaticMeshActor",
		meta=(AllowPrivateAccess=true, ShowInnerProperties, ShowOnlyInnerProperties))
	TObjectPtr<UInstancedStaticMeshComponent> InstanceManager;

	#if WITH_EDITORONLY_DATA
		UPROPERTY(EditAnywhere, Category = "Generation")
		int GenerationSeed = 0;

		UPROPERTY(EditAnywhere, Category = "Generation")
		TArray<FInstanceArrayOperation> ArrayGenerators;

		UPROPERTY(VisibleAnywhere)
		UBillboardComponent* BillboardComp;
	#endif

public:
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category="InstancedStaticMeshActor",
		meta=(MakeEditWidget))
	TArray<FTransform> InstanceTransforms;


	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "InstancedStaticMeshActor")
	bool bUseWorldTransforms = false;
public:

	AInstancedStaticMeshActor();
	virtual void PostActorCreated() override;

	UFUNCTION(BlueprintCallable, CallInEditor, Category = "InstancedStaticMeshActor")
	void RespawnInstances();

	/*
	 * Uses the actor's transform to add an instance to this instanced mesh actor. The actor does not need to be
	 * a StaticMeshActor. The actor is destroyed afterwords.
	 */
	UFUNCTION(BlueprintCallable, Category = "InstancedStaticMeshActor")
	void AddActorAsInstance(AActor* Actor);

	#if WITH_EDITOR

		UFUNCTION(BlueprintCallable, CallInEditor, Category = "InstancedStaticMeshActor")
		void RespawnInstancesWithNewSeed();

		/*
		 * Used to center all transforms onto the actor's location. This is often needed for array generation,
		 * as translative transforms do not center them.
		 */
		UFUNCTION(BlueprintCallable, CallInEditor, Category = "InstancedStaticMeshActor")
		void CenterInstances();

		void PostEditChangeProperty(FPropertyChangedEvent& Event) override;

		UFUNCTION(BlueprintCallable, Category = "InstancedStaticMeshActor")
		void SetInstances(TArray<AStaticMeshActor*> MeshActors);

		UFUNCTION(BlueprintCallable, CallInEditor, Category = "Generation")
		void ConstructFromArrayOps();
		void ConstructFromArrayOps_Inner(FTransform Transform, int OpIndex, FRandomStream& Random);

		UFUNCTION(BlueprintCallable, CallInEditor, Category = "InstancedStaticMeshActor")
		void BreakOutInstances();

		/* This will add a new point that is duplicated as the last point in the instance array. */
		UFUNCTION(BlueprintCallable, CallInEditor, Category = "InstancedStaticMeshActor")
		void AddNewPoint();

		FTransform GetRandomTransform(FRandomStream& Random, const FTransform& Min, const FTransform& Max);

		FVector GetRandomVector(FRandomStream& Random, const FVector& Min, const FVector& Max);
		FRotator GetRandomRotator(FRandomStream& Random, const FRotator& Min, const FRotator& Max);

		FTransform ComposeTransformUnscaledTranslation(const FTransform& A, const FTransform& B) const;
	#endif
};
