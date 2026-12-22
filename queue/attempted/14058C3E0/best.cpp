#include <intrin.h>
#include <new>

struct Control_14058C3E0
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

struct Shared_14058C3E0
{
    void* pObject;
    Control_14058C3E0* pControl;

    Shared_14058C3E0(const Shared_14058C3E0& tOther)
        : pObject(tOther.pObject), pControl(tOther.pControl)
    {
        if (pControl && !pControl->Acquire())
            pObject = nullptr;
    }

    ~Shared_14058C3E0()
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

struct Triple_14058C3E0 { float aValues[3]; };
struct Quad_14058C3E0 { float aValues[4]; };
struct Block_14058C3E0 { double aValues[12]; };

struct Record_140597870
{
    Shared_14058C3E0 tOwner;
    void* pKey;
    Triple_14058C3E0 tTriple;
    Quad_14058C3E0 tQuad;
    Block_14058C3E0 tBlock;
    void* pValue;
    char _unk0xA0[0x40];
    bool bActive;

    Record_140597870(Shared_14058C3E0 tRef, void* nId, Triple_14058C3E0 tA, Quad_14058C3E0 tB, Block_14058C3E0 tC, void* nArg)
        : tOwner(tRef), pKey(nId), tTriple(tA), tQuad(tB), tBlock(tC), pValue(nArg), bActive(false)
    {
    }
};

struct Vector_14059E450
{
    Record_140597870* pData;
    unsigned long long nSize;
    unsigned long long nCapacity : 63;
    unsigned long long bFixed : 1;

    void Reserve(unsigned long long nCount);   // 0x000000014059E450
};

__forceinline void Construct(Record_140597870* p, Triple_14058C3E0 a, const Shared_14058C3E0& tOwner, void* nKey, Quad_14058C3E0 b, Block_14058C3E0 c, void* nValue)
{
    new (p) Record_140597870(tOwner, nKey, a, b, c, nValue);
}
// Append a record constructed from a shared owner and the supplied value blocks.
// 0x000000014058C3E0
Record_140597870* sub_000000014058C3E0(Vector_14059E450* pDest, const Shared_14058C3E0& tOwner,
    void* const& nKey, const Triple_14058C3E0& tTriple, const Quad_14058C3E0& tQuad,
    const Block_14058C3E0& tBlock, void* const& nValue)
{
    if (pDest->nSize == pDest->nCapacity)
        pDest->Reserve(pDest->nCapacity + 1);
    Record_140597870* pNext = pDest->pData + pDest->nSize;
    Construct(pNext, tTriple, tOwner, nKey, tQuad, tBlock, nValue);
    ++pDest->nSize;
    return pNext;
}
