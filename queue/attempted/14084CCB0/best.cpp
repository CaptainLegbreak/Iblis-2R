extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pSRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pSRWLock);

struct IAllocator_415AEB00
{
	virtual void Slot0();
	virtual void Slot1();
	virtual void Slot2();
	virtual void Slot3();
	virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Pool_14084CCB0;
typedef void (*PoolFree_14084CCB0)(Pool_14084CCB0* pThis, void* pMemory);
struct Pool_14084CCB0
{
	PoolFree_14084CCB0* pVtbl;
};
extern Pool_14084CCB0 g_0000000141D0B5C0;   // 0x0000000141D0B5C0
// iblis: differs the pool object is used here through its vtable; the init unit only stores the vtable pointer

extern char g_0000000141E4BEB8[];   // 0x0000000141E4BEB8

struct Entry_14084CCB0
{
	volatile long nRefs;                // 0x00
	char aPad04[0x38 - 0x04];
	void* pBuffer;                      // 0x38
	char aPad40[0x48 - 0x40];
	long long nCapacity;                // 0x48
};

void sub_0000000140851BE0(void* pRegistry, void** ppKey);   // 0x0000000140851BE0
void sub_000000014084C910(Entry_14084CCB0* pEntry);   // 0x000000014084C910

// Drops one reference; the last one unregisters the entry, destroys it and returns its memory.
// 0x000000014084CCB0
void sub_000000014084CCB0(Entry_14084CCB0* pEntry)
{
	AcquireSRWLockExclusive(g_0000000141E4BEB8);
	if (_InterlockedExchangeAdd(&pEntry->nRefs, -1) == 1)
	{
		sub_0000000140851BE0(nullptr, &pEntry->pBuffer);
		ReleaseSRWLockExclusive(g_0000000141E4BEB8);
		sub_000000014084C910(pEntry);
		if (pEntry)
		{
			if (pEntry->nCapacity >= 0)
			{
				void* pBuffer = pEntry->pBuffer;
				sub_0000000140BB4BD0()->Free(pBuffer);
			}
			g_0000000141D0B5C0.pVtbl[4](&g_0000000141D0B5C0, pEntry);
		}
		return;
	}
	ReleaseSRWLockExclusive(g_0000000141E4BEB8);
}
