extern "C" long _InterlockedIncrement(volatile long* pAddend);
#pragma intrinsic(_InterlockedIncrement)

inline void* operator new(unsigned long long, void* pWhere)
{
    return pWhere;
}

struct Counted_140F76DD0
{
    void* pVtbl;                // 0x00
    volatile long nRefCount;    // 0x08
};

// An intrusive reference.
struct Ref_140F76DD0
{
    Counted_140F76DD0* pObject;

    Ref_140F76DD0(const Ref_140F76DD0& tOther) : pObject(tOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->nRefCount);
    }
};

struct Array_1407ECDB0
{
    unsigned long long* pData;   // 0x00
    unsigned int nCount;   // 0x08
    unsigned int nCapacity;   // 0x0C
};
bool sub_00000001407E61B0(Array_1407ECDB0* pArray, unsigned int nCapacity);   // 0x00000001407E61B0

struct List_140F76DD0
{
    int nKind;                  // 0x00
    Array_1407ECDB0 tItems;     // 0x08
};

inline void Assign_140F76DD0(Array_1407ECDB0* pArray, const Ref_140F76DD0* pSource, unsigned int nCount)
{
    if (!pSource || !nCount)
        return;
    if (!sub_00000001407E61B0(pArray, nCount))
        return;
    Ref_140F76DD0* pDest = (Ref_140F76DD0*)pArray->pData;
    pArray->nCount = nCount;
    for (unsigned int i = 0; i < pArray->nCount; ++i)
        new (&pDest[i]) Ref_140F76DD0(pSource[i]);
}

// Copy constructor: the kind, then a copy of every reference.
// 0x0000000140F76DD0
List_140F76DD0* sub_0000000140F76DD0(List_140F76DD0* pThis, const List_140F76DD0* pOther)
{
    pThis->nKind = pOther->nKind;
    pThis->tItems.pData = nullptr;
    *(unsigned long long*)&pThis->tItems.nCount = 0;
    Assign_140F76DD0(&pThis->tItems, (const Ref_140F76DD0*)pOther->tItems.pData, pOther->tItems.nCount);
    return pThis;
}
