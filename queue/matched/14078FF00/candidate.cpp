#include <intrin.h>
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }
struct Shared_140790570
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    char aUnknown0C[0x2C - 0x0C];
    bool bFlag;                             // 0x2C
};
// A counted reference: copying adds one.
struct Ref_140790570
{
    Shared_140790570* pShared;

    Ref_140790570() {}
    Ref_140790570(Shared_140790570* p) : pShared(p)
    {
        if (pShared)
            _InterlockedIncrement(&pShared->nRefs);
    }
};
struct RefArray_140790570
{
    Ref_140790570* pData;                   // 0x00
    unsigned int nLength;                   // 0x08
    unsigned int nReserved;                 // 0x0C

    Ref_140790570* AddLast();
};
bool sub_000000014078B190(RefArray_140790570* pArray, unsigned int nNewCapacity);   // 0x000000014078B190
// iblis: differs this unit's own view of the array, typed by its counted references; same layout
inline Ref_140790570* RefArray_140790570::AddLast()
{
    unsigned int nIndex = *(volatile unsigned int*)&nLength;
    if (nIndex < nReserved || sub_000000014078B190(this, nIndex + 1))
    {
        nLength = nIndex + 1;
        return &pData[nIndex];
    }
    return nullptr;
}
struct Owner_140790570
{
    char aUnknown00[0x18];
    RefArray_140790570 tSource;             // 0x18
    RefArray_140790570 tUnique;             // 0x28
};
inline bool Exists_14078FF00(const Owner_140790570* pOwner, Shared_140790570* p)
{
    for (unsigned int i = 0; i < pOwner->tSource.nLength; ++i)
    {
        if (p == pOwner->tSource.pData[i].pShared)
            return true;
    }
    return false;
}
struct Result_14078FF00
{
    Shared_140790570* p;
};
void sub_000000014078FC40(Owner_140790570* pOwner, Result_14078FF00* pResult, void* pFirst, void* pSecond, bool bFlag);   // 0x000000014078FC40
__declspec(noalias) void sub_0000000140790570(Owner_140790570* pOwner);   // 0x0000000140790570

// Makes the entry through 0x14078FC40, adds it to the owner's list unless it is there already, and rebuilds the unique list.
// 0x000000014078FF00
Result_14078FF00* sub_000000014078FF00(Owner_140790570* pOwner, Result_14078FF00* pResult, void* pFirst, void* pSecond, bool bFlag)
{
    Result_14078FF00 tNew;
    sub_000000014078FC40(pOwner, &tNew, pFirst, pSecond, bFlag);
    Shared_140790570* p = tNew.p;
    if (!p)
    {
        pResult->p = nullptr;
        return pResult;
    }
    if (!Exists_14078FF00(pOwner, p))
    {
        Ref_140790570* pSlot = pOwner->tSource.AddLast();
        if (pSlot)
        {
            new (pSlot) Ref_140790570(p);
            p = tNew.p;
        }
    }
    if (p->bFlag != bFlag)
        p->bFlag = bFlag;
    sub_0000000140790570(pOwner);
    pResult->p = p;
    return pResult;
}
