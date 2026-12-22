struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct sub_0000000140BC7BB0_Object;
struct Shared_140144890
{
    char aUnk0000[0x4688];
    volatile long nRefCount;   // 0x4688
};
void sub_00000001408E62C0(Shared_140144890* pObject);   // 0x00000001408E62C0
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180
extern sub_0000000140BC7BB0_Object g_0000000141E4EBB0;   // 0x0000000141E4EBB0
extern _RTL_SRWLOCK g_0000000141E4EC48;                  // 0x0000000141E4EC48

struct Ref_1408D1CF0
{
    Shared_140144890* pObject;
};
void sub_00000001408D1CF0(Ref_1408D1CF0* pRef, Shared_140144890* pNew);   // 0x00000001408D1CF0

// Drops a reference; the last one cleans the object up and returns it to the free list.
__forceinline void Release_1408D1290(Shared_140144890* pObject)
{
    if (pObject && _InterlockedExchangeAdd(&pObject->nRefCount, -1) == 1)
    {
        sub_00000001408E62C0(pObject);
        AcquireSRWLockExclusive(&g_0000000141E4EC48);
        sub_0000000140BC8180(&g_0000000141E4EBB0, reinterpret_cast<char*>(pObject));
        ReleaseSRWLockExclusive(&g_0000000141E4EC48);
    }
}

struct Shared_00000001415BB330;
extern Shared_00000001415BB330* g_0000000141E4BF48;   // 0x0000000141E4BF48
void sub_00000001408CFB80();   // 0x00000001408CFB80

// 324 references.
extern char g_000000014208D7B0[2592];   // 0x000000014208D7B0

// A 0x20-byte slot whose first word is a reference.
struct Slot_1408D1290
{
    Shared_140144890* pObject;              // 0x00
    char unk0x08[0x18];
};
extern Slot_1408D1290 g_0000000141E4BF60[324];   // 0x0000000141E4BF60

// Drops every reference the two global tables hold, after the pending work (0x1408CFB80) when there is any.
// 0x00000001408D1290
void sub_00000001408D1290()
{
    if (g_0000000141E4BF48)
        sub_00000001408CFB80();
    unsigned long long nCount = 324;
    Ref_1408D1CF0* pRef = reinterpret_cast<Ref_1408D1CF0*>(g_000000014208D7B0);
    for (unsigned long long n = nCount; n; --n)
    {
        Ref_1408D1CF0* pThis = pRef;
        ++pRef;
        sub_00000001408D1CF0(pThis, nullptr);
    }
    Slot_1408D1290* pSlot = g_0000000141E4BF60;
    for (unsigned long long n = nCount; n; --n, ++pSlot)
    {
        Release_1408D1290(pSlot->pObject);
        pSlot->pObject = nullptr;
    }
}
