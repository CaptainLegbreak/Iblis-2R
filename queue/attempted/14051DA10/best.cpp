#include <intrin.h>
#include <new>

struct Control_14051DA10
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Dispose();
    virtual void Destroy();
    volatile long nStrong;
    volatile long nWeak;

    bool Acquire()
    {
        long n = nStrong;
        while (n)
        {
            long nOld = _InterlockedCompareExchange(&nStrong, n + 1, n);
            if (nOld == n)
                return true;
            n = nOld;
        }
        return false;
    }
};

struct Shared_14051DA10
{
    void* pObject;
    Control_14051DA10* pControl;

    Shared_14051DA10(const Shared_14051DA10& tOther)
        : pObject(tOther.pObject), pControl(tOther.pControl)
    {
        if (pControl && !pControl->Acquire())
            pObject = nullptr;
    }

    ~Shared_14051DA10()
    {
        if (pControl && _InterlockedDecrement(&pControl->nStrong) == 0)
        {
            pControl->Dispose();
            long n = _InterlockedExchangeAdd(&pControl->nWeak, -1);
            n -= 1;
            if (!n)
                pControl->Destroy();
        }
    }
};

struct Triple_14051DA10 { float aValues[3]; };
struct Quad_14051DA10 { float aValues[4]; };
struct Block_14051DA10 { double aValues[12]; };

struct Record_140528F40
{
    Shared_14051DA10 tOwner;
    void* pKey;
    Triple_14051DA10 tTriple;
    Quad_14051DA10 tQuad;
    Block_14051DA10 tBlock;
    void* pValue;
    char _unk0xA0[0x40];
    bool bActive;

    Record_140528F40(Shared_14051DA10 tRef, void* nId, Triple_14051DA10 tA, Quad_14051DA10 tB, Block_14051DA10 tC, void* nArg)
        : tOwner(tRef), pKey(nId), tTriple(tA), tQuad(tB), tBlock(tC), pValue(nArg), bActive(false)
    {
    }
};

struct Vector_14052FB20
{
    Record_140528F40* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bFixed : 1;

    void Reserve(unsigned long long nCount);   // 0x000000014052FB20
};

__forceinline void Construct(Record_140528F40* p, Triple_14051DA10 a, const Shared_14051DA10& tOwner, void* nKey, Quad_14051DA10 b, Block_14051DA10 c, void* nValue)
{
    new (p) Record_140528F40(tOwner, nKey, a, b, c, nValue);
}
// Append a record constructed from a shared owner and the supplied value blocks.
// 0x000000014051DA10
Record_140528F40* sub_000000014051DA10(Vector_14052FB20* pDest, const Shared_14051DA10& tOwner,
    void* const& nKey, const Triple_14051DA10& tTriple, const Quad_14051DA10& tQuad,
    const Block_14051DA10& tBlock, void* const& nValue)
{
    if (pDest->nSize == pDest->nCapacity)
        pDest->Reserve(pDest->nCapacity + 1);
    Record_140528F40* pNext = pDest->pData + pDest->nSize;
    Construct(pNext, tTriple, tOwner, nKey, tQuad, tBlock, nValue);
    ++pDest->nSize;
    return pNext;
}
