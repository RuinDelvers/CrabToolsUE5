#include "Settings/CrabToolsEditorSettings.h"
#include "Engine/DataTable.h"
#include "GameplayTagsManager.h"
#include "AssetRegistry/AssetRegistryModule.h"

UCrabToolsEditorSettings::UCrabToolsEditorSettings()
{
	FAssetRegistryModule::GetRegistry().OnAssetUpdated().AddUFunction(
		this,
		GET_FUNCTION_NAME_CHECKED(UCrabToolsEditorSettings, OnAssetsUpdated));

	FAssetRegistryModule::GetRegistry().OnAssetUpdatedOnDisk().AddUFunction(
		this,
		GET_FUNCTION_NAME_CHECKED(UCrabToolsEditorSettings, OnAssetsUpdated));
}

#if WITH_EDITOR

void UCrabToolsEditorSettings::PostEditChangeProperty(FPropertyChangedEvent& Event)
{
	Super::PostEditChangeProperty(Event);

	if (Event.GetPropertyName() == GET_MEMBER_NAME_CHECKED(UCrabToolsEditorSettings, TagKeyTables))
	{
		for (const auto& Pair : this->TagKeyTables)
		{
			this->SyncTables(Pair.Key.LoadSynchronous(), Pair.Value.TagTable.LoadSynchronous());
		}
	}

	this->TryUpdateDefaultConfigFile();
}
#endif

/* Simple helper function for SyncTables. */
static void AddTagRow(UDataTable* SourceTable, UDataTable* TagTable, FName RowKey)
{
	FGameplayTagTableRow Row;
	Row.Tag = RowKey;
	TagTable->AddRow(RowKey, Row);
	TagTable->Modify();
}

void UCrabToolsEditorSettings::SyncTables(UDataTable* SourceTable, UDataTable* TagTable)
{
	if (!(SourceTable && TagTable)) { return; }

	FGameplayTag RootTag = this->TagKeyTables[SourceTable].RootTag;

	for (const auto& RowKey : SourceTable->GetRowNames())
	{
		if (RootTag.IsValid())
		{
			// Need to check StartsWith as the row isn't a tag, will not be able to be convertd into one yet.
			if (RowKey.ToString().StartsWith(RootTag.ToString()))
			{
				AddTagRow(SourceTable, TagTable, RowKey);
			}
			else
			{
				UE_LOG(LogTemp, Error, TEXT("Found invalid row key %s in table %s"),
					*RowKey.ToString(),
					*SourceTable->GetName());
			}
		}
		else if (!TagTable->FindRowUnchecked(RowKey))
		{
			AddTagRow(SourceTable, TagTable, RowKey);
		}
	}
}

void UCrabToolsEditorSettings::OnAssetsUpdated(const FAssetData& Data)
{
	auto Asset = Data.GetAsset();

	if (auto Table = Cast<UDataTable>(Asset))
	{
		if (this->TagKeyTables.Contains(Table))
		{
			this->SyncTables(Table, this->TagKeyTables[Table].TagTable.LoadSynchronous());
		}
	}	
}
