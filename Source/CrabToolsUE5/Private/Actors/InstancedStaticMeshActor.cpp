#include "Actors/InstancedStaticMeshActor.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/BillboardComponent.h"
#include "Engine/StaticMeshActor.h"

#define LOCTEXT_NAMESPACE "InstancedStaticMeshActor"

AInstancedStaticMeshActor::AInstancedStaticMeshActor()
{
	this->InstanceManager = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("InstanceManager"));
	this->InstanceManager->SetMobility(EComponentMobility::Static);

	this->SetRootComponent(this->InstanceManager);

	#if WITH_EDITOR
		static ConstructorHelpers::FObjectFinderOptional<UTexture2D> Icon(
			TEXT("/Engine/EditorResources/EmptyActor.EmptyActor"));
		

		this->BillboardComp = CreateEditorOnlyDefaultSubobject<UBillboardComponent>(TEXT("Billboard"));
		this->BillboardComp->Sprite = Icon.Get();
		this->BillboardComp->bHiddenInGame = true;
		this->BillboardComp->SetupAttachment(this->RootComponent);
		this->BillboardComp->SetRelativeLocation_Direct(50 * FVector::UpVector);
		this->BillboardComp->SetSimulatePhysics(false);
	#endif
}

void AInstancedStaticMeshActor::PostActorCreated()
{
	this->RespawnInstances();
}

void AInstancedStaticMeshActor::RespawnInstances()
{
	this->InstanceManager->ClearInstances();

	if (!this->InstanceManager->GetStaticMesh()) { return; }

	this->InstanceManager->AddInstances(
		this->InstanceTransforms, false, this->bUseWorldTransforms, true);
}

#if WITH_EDITOR

void AInstancedStaticMeshActor::PostEditChangeProperty(FPropertyChangedEvent& Event)
{
	Super::PostEditChangeProperty(Event);

	this->RespawnInstances();
}

void AInstancedStaticMeshActor::SetInstances(TArray<AStaticMeshActor*> MeshActors)
{
	if (MeshActors.Num() == 0) { return; }

	// Get the details from the first actor.
	UStaticMesh* Mesh = MeshActors[0]->GetStaticMeshComponent()->GetStaticMesh();

	if (!Mesh) { return; }

	this->InstanceManager->SetStaticMesh(Mesh);

	int index = 0;
	for (auto& Mats : MeshActors[0]->GetStaticMeshComponent()->GetMaterials())
	{
		this->InstanceManager->SetMaterial(index, Mats);
		index += 1;
	}

	FName NewFolderPath = MeshActors[0]->GetFolderPath();

	// Computer the center location of all the meshes as our new location.
	FVector Center;

	for (auto& Actor : MeshActors)
	{
		if (Actor) Center += Actor->GetActorLocation();
	}

	Center /= MeshActors.Num();

	this->SetActorLocation(Center);

	this->InstanceTransforms.Empty(MeshActors.Num());

	// Computer Total transforms of each instance.
	for (auto& Actor : MeshActors)
	{
		FTransform ATrans = Actor->GetActorTransform();
		ATrans.SetLocation(ATrans.GetLocation() - Center);

		this->InstanceTransforms.Add(ATrans);

		Actor->Destroy();
	}

	this->SetFolderPath(NewFolderPath);
	this->RespawnInstances();
}

void AInstancedStaticMeshActor::ConstructFromArrayOps()
{
	if (!this->ArrayGenerators.IsEmpty())
	{
		FRandomStream Random(this->GenerationSeed);
		this->Modify();

		this->InstanceTransforms.Empty();
		this->ConstructFromArrayOps_Inner(FTransform(), 0, Random);
		this->RespawnInstances();
	}
}

void AInstancedStaticMeshActor::ConstructFromArrayOps_Inner(FTransform Transform, int OpIndex, FRandomStream& Random)
{
	auto& Op = this->ArrayGenerators[OpIndex];

	for (int i = 0; i < Op.Amount; ++i)
	{
		Transform = this->ComposeTransformUnscaledTranslation(Transform, Op.Transform);

		if (OpIndex == this->ArrayGenerators.Num() - 1)
		{
			this->InstanceTransforms.Add(
				Op.bAddRandomness 
				? this->ComposeTransformUnscaledTranslation(Transform, this->GetRandomTransform(Random, Op.MinTransform, Op.MaxTransform))
				: Transform);
		}
		else
		{
			this->ConstructFromArrayOps_Inner(
				Op.bAddRandomness
				? this->ComposeTransformUnscaledTranslation(Transform, this->GetRandomTransform(Random, Op.MinTransform, Op.MaxTransform))
				: Transform,
				OpIndex + 1,
				Random);
		}
	}
}

void AInstancedStaticMeshActor::BreakOutInstances()
{
	for (int i = 0; i < this->InstanceManager->GetInstanceCount(); ++i)
	{
		FActorSpawnParameters Params;
		FTransform Trans;

		this->InstanceManager->GetInstanceTransform(i, Trans, true);

		auto SMActor = Cast<AStaticMeshActor>(this->GetWorld()->SpawnActor(
			AStaticMeshActor::StaticClass(),
			&Trans,
			Params));

		SMActor->GetStaticMeshComponent()->SetStaticMesh(this->InstanceManager->GetStaticMesh());

		int index = 0;
		for (auto& Mat : this->InstanceManager->GetMaterials())
		{
			SMActor->GetStaticMeshComponent()->SetMaterial(index, Mat);
			index += 1;
		}

		SMActor->SetFolderPath(this->GetFolderPath());
	}

	this->Destroy();
}

void AInstancedStaticMeshActor::AddNewPoint()
{
	FTransform Value = this->InstanceTransforms.Last();
	this->InstanceTransforms.Add(Value);
	this->RespawnInstances();
}

FTransform AInstancedStaticMeshActor::GetRandomTransform(FRandomStream& Random, const FTransform& Min, const FTransform& Max)
{
	FVector Translation = this->GetRandomVector(Random, Min.GetLocation(), Max.GetLocation());
	FRotator Rotation = this->GetRandomRotator(Random, Min.GetRotation().Rotator(), Max.GetRotation().Rotator());
	FVector Scale = this->GetRandomVector(Random, Min.GetScale3D(), Max.GetScale3D());

	return FTransform(Rotation, Translation, Scale);
}
FVector AInstancedStaticMeshActor::GetRandomVector(FRandomStream& Random, const FVector& Min, const FVector& Max)
{
	return FVector(
		Random.FRandRange(Min.X, Max.X),
		Random.FRandRange(Min.Y, Max.Y),
		Random.FRandRange(Min.Z, Max.Z)
	);
}

FRotator AInstancedStaticMeshActor::GetRandomRotator(FRandomStream& Random, const FRotator& Min, const FRotator& Max)
{
	return FRotator(
		Random.FRandRange(Min.Pitch, Max.Pitch),
		Random.FRandRange(Min.Yaw, Max.Yaw),
		Random.FRandRange(Min.Roll, Max.Roll)
	);
}

FTransform AInstancedStaticMeshActor::ComposeTransformUnscaledTranslation(const FTransform& A, const FTransform& B) const
{
	FQuat ScaleRot = B.GetRotation();
	FVector Translation = (ScaleRot * A.GetLocation()) + B.GetLocation();
	FQuat Rotation = A.GetRotation() * ScaleRot;
	FVector Scale = A.GetScale3D() * B.GetScale3D();

	return FTransform(Rotation, Translation, Scale);
}

void AInstancedStaticMeshActor::AddActorAsInstance(AActor* Actor)
{
	if (IsValid(Actor))
	{
		this->Modify();

		FTransform InstanceTransform(
			Actor->GetActorRotation().Quaternion(),
			Actor->GetActorLocation() - this->GetActorLocation(),
			Actor->GetActorScale3D());

		this->InstanceTransforms.Add(InstanceTransform);
		this->RespawnInstances();
		Actor->Destroy();
	}
}

void AInstancedStaticMeshActor::RespawnInstancesWithNewSeed()
{
	this->Modify();
	this->InstanceManager->InstancingRandomSeed = FMath::Rand();
	this->RespawnInstances();
}

void AInstancedStaticMeshActor::CenterInstances()
{
	this->Modify();
	FVector Center;

	for (const auto& Transform : this->InstanceTransforms)
	{
		Center += Transform.GetLocation();
	}

	Center /= this->InstanceTransforms.Num();

	for (auto& Transform : this->InstanceTransforms)
	{
		Transform.SetLocation(Transform.GetLocation() - Center);
	}

	this->RespawnInstances();
}

#endif

#undef LOCTEXT_NAMESPACE