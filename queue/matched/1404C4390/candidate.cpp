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
#pragma intrinsic(_InterlockedExchangeAdd)

struct SharedRef_00000001404C4390
{
    Shared_14011F490* pObject;

    void Release()
    {
        Shared_14011F490* p = pObject;
        if (p && _InterlockedExchangeAdd(&p->nRefCount, -1) == 1)
        {
            sub_0000000140874E90(p);
            AcquireSRWLockExclusive(&g_0000000141D5F998);
            sub_0000000140B4DDE0(&g_0000000141D5F900, reinterpret_cast<char*>(p));
            ReleaseSRWLockExclusive(&g_0000000141D5F998);
        }
    }
};

// Move assignment: drops the held reference and takes the other's.
// 0x00000001404C4390
SharedRef_00000001404C4390* sub_00000001404C4390(SharedRef_00000001404C4390* pThis, SharedRef_00000001404C4390* pOther)
{
    pThis->Release();
    pThis->pObject = pOther->pObject;
    pOther->pObject = nullptr;
    return pThis;
}
