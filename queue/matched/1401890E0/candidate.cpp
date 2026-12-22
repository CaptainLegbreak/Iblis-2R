struct InsertResult_1401890E0
{
	void* pNode;
	void* pPrev;
	void* pNext;
	bool bInserted;
};

struct Set_1401890E0
{
	InsertResult_1401890E0 Emplace(const int& nValue);   // 0x0000000140140430
};

struct Target_1401890E0
{
	char pad00[0x98];
	Set_1401890E0 tSet;   // +0x98
};

struct Owner_1401890E0
{
	void* p00;
	Target_1401890E0* pTarget;   // +0x08

	void Add(const int& nValue);
};

// 0x00000001401890E0
void Owner_1401890E0::Add(const int& nValue)
{
	Target_1401890E0* pOwnerTarget = pTarget;
	int nCopy = nValue;
	if (nCopy != 3)
	{
		pOwnerTarget->tSet.Emplace(nCopy);
	}
}
