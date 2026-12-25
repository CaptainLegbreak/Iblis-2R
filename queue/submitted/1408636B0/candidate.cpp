// Sifts a hole down a heap of shared references ordered by the u32 key at the start of each object, then pushes the
// held reference back up (the STL's pop-heap hole step); moving a reference drops the one it replaces.
#include <iso646.h>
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
    unsigned int nKey;         // 0x0000
    char aUnk0004[0x4688 - 4];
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

SharedRef_00000001404C4390* sub_00000001404C4390(SharedRef_00000001404C4390* pThis, SharedRef_00000001404C4390* pOther);   // 0x00000001404C4390

namespace
{
__forceinline void MoveInto(SharedRef_00000001404C4390& tTo, SharedRef_00000001404C4390& tFrom)
{
    tTo.Release();
    tTo.pObject = tFrom.pObject;
    tFrom.pObject = nullptr;
}
}

struct Less_1408636B0
{
    bool operator()(const SharedRef_00000001404C4390& a, const SharedRef_00000001404C4390& b) const { return a.pObject->nKey < b.pObject->nKey; }
};

// 0x00000001408636B0
void sub_00000001408636B0(SharedRef_00000001404C4390* pFirst, long long nHole, long long nBottom, SharedRef_00000001404C4390&& tValue, Less_1408636B0 tLess)
{
    const long long nTop = nHole;
    long long nChild = 2 * nHole + 2;
    while (nChild < nBottom)
    {
        if (tLess(pFirst[nChild], pFirst[nChild - 1]))
            --nChild;
        MoveInto(pFirst[nHole], pFirst[nChild]);
        // non-original: an empty loop (no code is left of it), for the weight of nChild in the choice of registers
        if ((int)(long long)nChild)
        {
            for (int nOnce = 1; nOnce < 2; ++nOnce)
            {
            }
        }
        nHole = nChild;
        nChild = 2 * nChild + 2;
    }
    if (nChild == nBottom)
    {
        sub_00000001404C4390(&pFirst[nHole], &pFirst[nChild - 1]);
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
    sub_00000001404C4390(&pFirst[nHole], &tValue);
}


