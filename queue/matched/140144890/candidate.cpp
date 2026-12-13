struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct sub_0000000140BC7BB0_Allocator
{
    virtual void Unknown00() = 0;
    virtual void Unknown08() = 0;
    virtual void Unknown10() = 0;
    virtual void Unknown18() = 0;
    virtual void Free(void* pMemory) = 0;
};

struct sub_0000000140BC7BB0_Object
{
    sub_0000000140BC7BB0_Allocator* pAllocator;
    unsigned char aUnknown08[0x70];
    void* pMemory;
    unsigned char aUnknown80[4];
    int nCount;
    unsigned char aUnknown88[0xC];
    int nState;
};

struct Shared_140144890
{
    char aUnk0000[0x4688];
    volatile long nRefCount;   // 0x4688
};

void sub_00000001408E62C0(Shared_140144890* pObject);   // 0x00000001408E62C0
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180
extern sub_0000000140BC7BB0_Object g_0000000141E4EBB0;   // 0x0000000141E4EBB0
extern _RTL_SRWLOCK g_0000000141E4EC48;                  // 0x0000000141E4EC48

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

// Drops a reference; the last one cleans the object up and returns it to the free list.
// 0x0000000140144890
void sub_0000000140144890(Shared_140144890** ppObject)
{
    Shared_140144890* pObject = *ppObject;
    if (pObject && _InterlockedExchangeAdd(&pObject->nRefCount, -1) == 1)
    {
        sub_00000001408E62C0(pObject);
        AcquireSRWLockExclusive(&g_0000000141E4EC48);
        sub_0000000140BC8180(&g_0000000141E4EBB0, reinterpret_cast<char*>(pObject));
        ReleaseSRWLockExclusive(&g_0000000141E4EC48);
    }
}
