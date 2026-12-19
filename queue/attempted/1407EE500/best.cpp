// Copy-assigns an array of reference-counted pointers: drops this array's references (destroying objects whose
// count reaches zero), then grows it if needed and copies the other array's pointers, adding a reference to each.
#include <intrin.h>

#include <new>

struct RefCounted_00000001407EE500
{
    virtual void Slot0();
    virtual void Destroy();
    long volatile nRefs;                    // 0x08
};

struct Ref_00000001407EE500
{
    RefCounted_00000001407EE500* pObject;

    __forceinline Ref_00000001407EE500(const Ref_00000001407EE500& tOther) : pObject(tOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->nRefs);
    }
    __forceinline ~Ref_00000001407EE500()
    {
        RefCounted_00000001407EE500* p = pObject;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            p->Destroy();
    }
};

struct Array_00000001407EE500;
bool sub_00000001407EA450(Array_00000001407EE500* pThis, unsigned int nCapacity);   // 0x00000001407EA450

struct Array_00000001407EE500
{
    Ref_00000001407EE500* pData;            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};

static __forceinline void CopyConstruct_00000001407EE500(Ref_00000001407EE500* pDest, const Array_00000001407EE500* pSource, unsigned int nCount)
{
    if (!nCount)
        return;
    Ref_00000001407EE500* pSlot = pDest;
    for (unsigned long long i = 0; i < nCount; ++i, ++pSlot)
    {
        if (pSlot)
            new (pSlot) Ref_00000001407EE500(*(const Ref_00000001407EE500*)((const char*)pSlot + ((const char*)pSource->pData - (const char*)pDest)));
    }
}

// 0x00000001407EE500
void sub_00000001407EE500(Array_00000001407EE500* pThis, const Array_00000001407EE500* pOther)
{
    if (pOther->pData == pThis->pData)
        return;
    unsigned int nOld = pThis->nSize;
    Ref_00000001407EE500* pEnd = pThis->pData + nOld;
    for (int i = -(int)nOld; i < 0; ++i)
        pEnd[i].~Ref_00000001407EE500();
    pThis->nSize = 0;
    if (!pOther->pData)
        return;
    unsigned int nSize = pOther->nSize;
    if (!nSize)
        return;
    if (nSize > pThis->nCapacity && !sub_00000001407EA450(pThis, nSize))
        return;
    Ref_00000001407EE500* pDest = pThis->pData;
    pThis->nSize = nSize;
    CopyConstruct_00000001407EE500(pDest, pOther, nSize);
}
