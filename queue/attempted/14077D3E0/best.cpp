// Copy-assigns an array of reference-counted pointers: drops this array's references (destroying objects whose
// count reaches zero), then grows it if needed and copies the other array's pointers, adding a reference to each.
#include <intrin.h>

#include <new>

struct RefCounted_000000014077D3E0
{
    virtual void Slot0();
    virtual void Destroy();
    long volatile nRefs;                    // 0x08
};

struct Ref_000000014077D3E0
{
    RefCounted_000000014077D3E0* pObject;

    __forceinline Ref_000000014077D3E0(const Ref_000000014077D3E0& tOther) : pObject(tOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->nRefs);
    }
    __forceinline ~Ref_000000014077D3E0()
    {
        RefCounted_000000014077D3E0* p = pObject;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            p->Destroy();
    }
};

struct Array_000000014077D3E0;
bool sub_0000000140779330(Array_000000014077D3E0* pThis, unsigned int nCapacity);   // 0x0000000140779330

struct Array_000000014077D3E0
{
    Ref_000000014077D3E0* pData;            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};

static __forceinline void CopyConstruct_000000014077D3E0(Ref_000000014077D3E0* pDest, const Array_000000014077D3E0* pSource, unsigned int nCount)
{
    if (!nCount)
        return;
    Ref_000000014077D3E0* pSlot = pDest;
    for (unsigned long long i = 0; i < nCount; ++i, ++pSlot)
    {
        if (pSlot)
            new (pSlot) Ref_000000014077D3E0(*(const Ref_000000014077D3E0*)((const char*)pSlot + ((const char*)pSource->pData - (const char*)pDest)));
    }
}

// 0x000000014077D3E0
void sub_000000014077D3E0(Array_000000014077D3E0* pThis, const Array_000000014077D3E0* pOther)
{
    if (pOther->pData == pThis->pData)
        return;
    unsigned int nOld = pThis->nSize;
    Ref_000000014077D3E0* pEnd = pThis->pData + nOld;
    for (int i = -(int)nOld; i < 0; ++i)
        pEnd[i].~Ref_000000014077D3E0();
    pThis->nSize = 0;
    if (!pOther->pData)
        return;
    unsigned int nSize = pOther->nSize;
    if (!nSize)
        return;
    if (nSize > pThis->nCapacity && !sub_0000000140779330(pThis, nSize))
        return;
    Ref_000000014077D3E0* pDest = pThis->pData;
    pThis->nSize = nSize;
    CopyConstruct_000000014077D3E0(pDest, pOther, nSize);
}
