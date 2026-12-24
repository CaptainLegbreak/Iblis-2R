struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct sub_0000000140B4D810_Object;
struct Shared_14011F490
{
    char aUnk0000[0x4688];
    volatile long nRefCount;   // 0x4688
};
void sub_0000000140874E90(Shared_14011F490* pObject);   // 0x0000000140874E90
void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0
extern sub_0000000140B4D810_Object g_0000000141D5F900;   // 0x0000000141D5F900
extern _RTL_SRWLOCK g_0000000141D5F998;                  // 0x0000000141D5F998

struct Ref_1408607F0
{
    Shared_14011F490* pObject;
};
void sub_00000001408607F0(Ref_1408607F0* pRef, Shared_14011F490* pNew);   // 0x00000001408607F0

// Drops a reference; the last one cleans the object up and returns it to the free list.
__forceinline void Release_14085FD90(Shared_14011F490* pObject)
{
    if (pObject && _InterlockedExchangeAdd(&pObject->nRefCount, -1) == 1)
    {
        sub_0000000140874E90(pObject);
        AcquireSRWLockExclusive(&g_0000000141D5F998);
        sub_0000000140B4DDE0(&g_0000000141D5F900, reinterpret_cast<char*>(pObject));
        ReleaseSRWLockExclusive(&g_0000000141D5F998);
    }
}

struct Shared_000000014152CB90;
extern Shared_000000014152CB90* g_0000000141D5CCA0;   // 0x0000000141D5CCA0
void sub_000000014085E680();   // 0x000000014085E680

// 324 references.
extern Ref_1408607F0 g_0000000141F9E1A0;   // 0x0000000141F9E1A0

// A 0x20-byte slot whose first word is a reference.
struct Slot_14085FD90
{
    Shared_14011F490* pObject;              // 0x00
    char unk0x08[0x18];
};
extern Slot_14085FD90 g_0000000141D5CCC0[324];   // 0x0000000141D5CCC0

// Drops every reference the two global tables hold, after the pending work (0x14085E680) when there is any.
// 0x000000014085FD90
void sub_000000014085FD90()
{
    if (g_0000000141D5CCA0)
        sub_000000014085E680();
    unsigned long long nCount = 324;
    Ref_1408607F0* pRef = &g_0000000141F9E1A0;
    for (unsigned long long n = nCount; n; --n)
    {
        Ref_1408607F0* pThis = pRef;
        ++pRef;
        sub_00000001408607F0(pThis, nullptr);
    }
    Slot_14085FD90* pSlot = g_0000000141D5CCC0;
    for (unsigned long long n = nCount; n; --n, ++pSlot)
    {
        Release_14085FD90(pSlot->pObject);
        pSlot->pObject = nullptr;
    }
}
