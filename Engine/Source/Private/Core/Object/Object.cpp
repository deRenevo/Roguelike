// Copyright deRenevo. All rights reserved.

#include "Core/Object/Object.h"

OObject::OObject(const FObjectSpawnParameters& objectSpawnParameters) : ObjectName(objectSpawnParameters.Name), UniqueId(GenerateUniqueId())
{
	RegistryIndex = AllObjects.size();
	AllObjects.push_back(this);
}

OObject::~OObject()
{
	if (const u32 Last = AllObjects.size() - 1; RegistryIndex != Last)
	{
		AllObjects[RegistryIndex] = AllObjects[Last];
		AllObjects[RegistryIndex]->RegistryIndex = RegistryIndex;
	}
	AllObjects.pop_back();
}

