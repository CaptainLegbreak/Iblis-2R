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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Pool_1407DBB70;
typedef void (*PoolFree_1407DBB70)(Pool_1407DBB70* pThis, void* pMemory);
struct Pool_1407DBB70
{
	PoolFree_1407DBB70* pVtbl;
};
extern Pool_1407DBB70 g_0000000141C1C3F0;   // 0x0000000141C1C3F0
// iblis: differs the pool object is used here through its vtable; the init unit only stores the vtable pointer

extern char g_0000000141D5CC08[];   // 0x0000000141D5CC08

struct Entry_1407DBB70
{
	volatile long nRefs;                // 0x00
	char aPad04[0x38 - 0x04];
	void* pBuffer;                      // 0x38
	char aPad40[0x48 - 0x40];
	long long nCapacity;                // 0x48
};

void sub_00000001407E0A30(void* pRegistry, void** ppKey);   // 0x00000001407E0A30
void sub_00000001407DB7D0(Entry_1407DBB70* pEntry);   // 0x00000001407DB7D0

// Drops one reference; the last one unregisters the entry, destroys it and returns its memory.
// 0x00000001407DBB70
void sub_00000001407DBB70(Entry_1407DBB70* pEntry)
{
	AcquireSRWLockExclusive(g_0000000141D5CC08);
	if (_InterlockedExchangeAdd(&pEntry->nRefs, -1) == 1)
	{
		sub_00000001407E0A30(nullptr, &pEntry->pBuffer);
		ReleaseSRWLockExclusive(g_0000000141D5CC08);
		sub_00000001407DB7D0(pEntry);
		if (pEntry)
		{
			if (pEntry->nCapacity >= 0)
			{
				void* pBuffer = pEntry->pBuffer;
				sub_0000000140B3AC60()->Free(pBuffer);
			}
			g_0000000141C1C3F0.pVtbl[4](&g_0000000141C1C3F0, pEntry);
		}
		return;
	}
	ReleaseSRWLockExclusive(g_0000000141D5CC08);
}
