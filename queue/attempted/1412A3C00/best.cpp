extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
extern "C" __declspec(dllimport) unsigned long GetCurrentThreadId();

struct InsertResult_1412A3C00
{
	void* pNode;      // +0x00
	void* pBucket;    // +0x08
	bool bInserted;   // +0x10
};

struct Set_1412A3C00
{
	InsertResult_1412A3C00 sub_000000014128D4E0(void* const& pValue);   // 0x000000014128D4E0
};

struct Owner_1412A3C00
{
	char pad00[0x38];
	Set_1412A3C00 tSet;   // +0x38

	void Add(void* pValue);
};

struct Debug_1412A3C00;
extern long long g_0000000141DCE268;   // 0x0000000141DCE268

struct Debug_1412A3C00
{
	unsigned long nThreadId;
	void Check() { unsigned long nId = GetCurrentThreadId(); (void)nId; }
};

// non-original: the compiler barrier emits no code and keeps the spill order of the original
inline void CheckThread_1412A3C00(Debug_1412A3C00* pDebug)
{
	_ReadWriteBarrier();
	if (pDebug)
		pDebug->Check();
}

// 0x00000001412A3C00
void Owner_1412A3C00::Add(void* pValue)
{
	_ReadWriteBarrier();   // non-original: as above
	CheckThread_1412A3C00(reinterpret_cast<Debug_1412A3C00*>(g_0000000141DCE268));
	tSet.sub_000000014128D4E0(pValue);
}
