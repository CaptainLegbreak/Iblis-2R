struct InsertResult_1401549D0
{
	void* pNode;
	void* pPrev;
	void* pNext;
	bool bInserted;
};

struct Set_1401549D0
{
	InsertResult_1401549D0 Emplace(const int& nValue);   // 0x000000014011B010
};

struct Target_1401549D0
{
	char pad00[0x98];
	Set_1401549D0 tSet;   // +0x98
};

struct Owner_1401549D0
{
	void* p00;
	Target_1401549D0* pTarget;   // +0x08

	void Add(const int& nValue);
};

// 0x00000001401549D0
void Owner_1401549D0::Add(const int& nValue)
{
	Target_1401549D0* pOwnerTarget = pTarget;
	int nCopy = nValue;
	if (nCopy != 3)
	{
		pOwnerTarget->tSet.Emplace(nCopy);
	}
}
