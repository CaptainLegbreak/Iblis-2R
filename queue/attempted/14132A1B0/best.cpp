extern "C" __declspec(dllimport) unsigned long GetCurrentThreadId();

struct InsertResult_14132A1B0
{
	void* pNode;      // +0x00
	void* pBucket;    // +0x08
	bool bInserted;   // +0x10
};

struct Set_14132A1B0
{
	InsertResult_14132A1B0 sub_0000000141313A70(void* const& pValue);   // 0x0000000141313A70
};

struct Owner_14132A1B0
{
	char pad00[0x38];
	Set_14132A1B0 tSet;   // +0x38

	void Add(void* pValue);
};

struct Debug_14132A1B0;
extern Debug_14132A1B0* g_0000000141EBD620;   // 0x0000000141EBD620

struct Debug_14132A1B0
{
	unsigned long nThreadId;
	void Check() { unsigned long nId = GetCurrentThreadId(); (void)nId; }
};

inline void CheckThread_14132A1B0(Debug_14132A1B0* pDebug)
{
	if (pDebug)
		pDebug->Check();
}

// 0x000000014132A1B0
void Owner_14132A1B0::Add(void* pValue)
{
	CheckThread_14132A1B0(g_0000000141EBD620);
	tSet.sub_0000000141313A70(pValue);
}
