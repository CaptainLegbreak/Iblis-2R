// Sifts a hole down a heap of shared references ordered by the u32 key at the start of each object, then pushes the
// held reference back up (the STL's pop-heap hole step); moving a reference drops the one it replaces.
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
    unsigned int nKey;         // 0x0000
    char aUnk0004[0x4688 - 4];
    volatile long nRefCount;   // 0x4688
};

void sub_00000001408E62C0(Shared_140144890* pObject);   // 0x00000001408E62C0
void sub_0000000140BC8180(void* pList, char* pObject);   // 0x0000000140BC8180
extern sub_0000000140BC7BB0_Object g_0000000141E4EBB0;   // 0x0000000141E4EBB0
extern _RTL_SRWLOCK g_0000000141E4EC48;                  // 0x0000000141E4EC48

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct SharedRef_0000000140532C30
{
    Shared_140144890* pObject;

    void Release()
    {
        Shared_140144890* p = pObject;
        if (p && _InterlockedExchangeAdd(&p->nRefCount, -1) == 1)
        {
            sub_00000001408E62C0(p);
            AcquireSRWLockExclusive(&g_0000000141E4EC48);
            sub_0000000140BC8180(&g_0000000141E4EBB0, reinterpret_cast<char*>(p));
            ReleaseSRWLockExclusive(&g_0000000141E4EC48);
        }
    }
};

SharedRef_0000000140532C30* sub_0000000140532C30(SharedRef_0000000140532C30* pThis, SharedRef_0000000140532C30* pOther);   // 0x0000000140532C30

namespace
{
__forceinline void MoveInto(SharedRef_0000000140532C30& tTo, SharedRef_0000000140532C30& tFrom)
{
    tTo.Release();
    tTo.pObject = tFrom.pObject;
    tFrom.pObject = nullptr;
}
}

struct Less_1408D4BB0
{
    bool operator()(const SharedRef_0000000140532C30& a, const SharedRef_0000000140532C30& b) const { return !(b.pObject->nKey <= a.pObject->nKey); }
};

// 0x00000001408D4BB0
void sub_00000001408D4BB0(SharedRef_0000000140532C30* pFirst, long long nHole, long long nBottom, SharedRef_0000000140532C30&& tValue, Less_1408D4BB0 tLess)
{
    const long long nTop = nHole;
    long long nChild = 2 * nHole + 2;
    while (nChild < nBottom)
    {
        if (tLess(pFirst[nChild], pFirst[nChild - 1]))
            --nChild;
        MoveInto(pFirst[nHole], pFirst[nChild]);
        nHole = nChild;
        nChild = 2 * nChild + 2;
    }
    if (nChild == nBottom)
    {
        sub_0000000140532C30(&pFirst[nHole], &pFirst[nChild - 1]);
        nHole = nChild - 1;
    }
    while (nHole > nTop)
    {
        const long long nParent = (nHole - 1) >> 1;
        if (!tLess(pFirst[nParent], tValue))
            break;
        MoveInto(pFirst[nHole], pFirst[nParent]);
        nHole = nParent;
    }
    sub_0000000140532C30(&pFirst[nHole], &tValue);
}
