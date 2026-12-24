struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000140B4D810_Allocator
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown18() = 0;
    virtual void Free(void* pMemory) = 0;
};

struct sub_0000000140B4D810_Object
{
    sub_0000000140B4D810_Allocator* pAllocator;
    unsigned char aUnknown08[0x70];
    void* pMemory;
    unsigned char aUnknown80[4];
    int nCount;
    unsigned char aUnknown88[0xC];
    int nState;
};

struct Shared_14011F490
{
    char aUnk0000[0x4688];
    volatile long nRefCount;   // 0x4688
};

void sub_0000000140874E90(Shared_14011F490* pObject);   // 0x0000000140874E90
void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0
extern sub_0000000140B4D810_Object g_0000000141D5F900;   // 0x0000000141D5F900
extern _RTL_SRWLOCK g_0000000141D5F998;                  // 0x0000000141D5F998

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

struct Ref_1408607F0
{
    Shared_14011F490* pObject;
};

// Assigns a new object to the reference: drops the old one (the last reference cleans it up and returns it to the
// free list), then stores and references the new one.
// 0x00000001408607F0
void sub_00000001408607F0(Ref_1408607F0* pRef, Shared_14011F490* pNew)
{
    Shared_14011F490* pObject = pRef->pObject;
    if (pNew == pObject)
        return;
    if (pObject && _InterlockedExchangeAdd(&pObject->nRefCount, -1) == 1)
    {
        sub_0000000140874E90(pObject);
        AcquireSRWLockExclusive(&g_0000000141D5F998);
        sub_0000000140B4DDE0(&g_0000000141D5F900, reinterpret_cast<char*>(pObject));
        ReleaseSRWLockExclusive(&g_0000000141D5F998);
    }
    pRef->pObject = pNew;
    if (pNew)
        _InterlockedIncrement(&pNew->nRefCount);
}
