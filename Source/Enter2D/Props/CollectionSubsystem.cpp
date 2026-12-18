#include "CollectionSubsystem.h"

int32 UCollectionSubsystem::AddToCollection(FName CollectionId, int32 Amount) {
	int32& Count = Counts.FindOrAdd(CollectionId);
	Count += Amount;

	OnCollectionChanged.Broadcast(CollectionId, Count);
	return Count;
}

int32 UCollectionSubsystem::GetCount(FName CollectionId) const {
	const int32* Count = Counts.Find(CollectionId);
	return Count != nullptr ? *Count : 0;
}
