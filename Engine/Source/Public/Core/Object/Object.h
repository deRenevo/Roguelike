// Copyright deRenevo. All rights reserved.

#pragma once

#include <memory>

#include "Core/Math/BasicTypes.h"

#include <string>
#include <vector>

struct FObjectSpawnParameters
{
	std::string Name = "";

	explicit FObjectSpawnParameters(const std::string& string = "Object") : Name(string)
	{
		// temp method
	}
};

class OObject
{
	friend struct std::default_delete<OObject>;
	// template<typename T>
	// friend std::unique_ptr<T> MakeDefaultObject(FObjectSpawnParameters);

	inline static std::vector<OObject*> AllObjects;

	std::string ObjectName = "None";
	u32 UniqueId;
	u32 RegistryIndex; //Index in vector for fast ears in destructor 
	bool bIsPendingKill = false;

	static u32 GenerateUniqueId()
	{
		static u32 NextId = 1;
		return NextId++;
	}

protected:
	explicit OObject(const FObjectSpawnParameters& objectSpawnParameters = FObjectSpawnParameters());
	virtual ~OObject();

public:
	//setters
	void SetIsPendingKill()
	{
		bIsPendingKill = true;
	}

	//getters
	const std::string& GetName() const
	{
		return ObjectName;
	}

	u32 GetUniqueId() const
	{
		return UniqueId;
	}

	bool GetIsPendingKill() const
	{
		return bIsPendingKill;
	}
};
