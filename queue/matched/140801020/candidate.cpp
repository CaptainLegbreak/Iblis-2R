#include <intrin.h>
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }
struct Shared_140801690
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
    char aUnknown0C[0x2C - 0x0C];
    bool bFlag;                             // 0x2C
};
// A counted reference: copying adds one.
struct Ref_140801690
{
    Shared_140801690* pShared;

    Ref_140801690() {}
    Ref_140801690(Shared_140801690* p) : pShared(p)
    {
        if (pShared)
            _InterlockedIncrement(&pShared->nRefs);
    }
};
struct RefArray_140801690
{
    Ref_140801690* pData;                   // 0x00
    unsigned int nLength;                   // 0x08
    unsigned int nReserved;                 // 0x0C

    Ref_140801690* AddLast();
};
bool sub_00000001407FC2B0(RefArray_140801690* pArray, unsigned int nNewCapacity);   // 0x00000001407FC2B0
// iblis: differs this unit's own view of the array, typed by its counted references; same layout
inline Ref_140801690* RefArray_140801690::AddLast()
{
    unsigned int nIndex = *(volatile unsigned int*)&nLength;
    if (nIndex < nReserved || sub_00000001407FC2B0(this, nIndex + 1))
    {
        nLength = nIndex + 1;
        return &pData[nIndex];
    }
    return nullptr;
}
struct Owner_140801690
{
    char aUnknown00[0x18];
    RefArray_140801690 tSource;             // 0x18
    RefArray_140801690 tUnique;             // 0x28
};
inline bool Exists_140801020(const Owner_140801690* pOwner, Shared_140801690* p)
{
    for (unsigned int i = 0; i < pOwner->tSource.nLength; ++i)
    {
        if (p == pOwner->tSource.pData[i].pShared)
            return true;
    }
    return false;
}
struct Result_140801020
{
    Shared_140801690* p;
};
void sub_0000000140800D60(Owner_140801690* pOwner, Result_140801020* pResult, void* pFirst, void* pSecond, bool bFlag);   // 0x0000000140800D60
__declspec(noalias) void sub_0000000140801690(Owner_140801690* pOwner);   // 0x0000000140801690

// Makes the entry through 0x140800D60, adds it to the owner's list unless it is there already, and rebuilds the unique list.
// 0x0000000140801020
Result_140801020* sub_0000000140801020(Owner_140801690* pOwner, Result_140801020* pResult, void* pFirst, void* pSecond, bool bFlag)
{
    Result_140801020 tNew;
    sub_0000000140800D60(pOwner, &tNew, pFirst, pSecond, bFlag);
    Shared_140801690* p = tNew.p;
    if (!p)
    {
        pResult->p = nullptr;
        return pResult;
    }
    if (!Exists_140801020(pOwner, p))
    {
        Ref_140801690* pSlot = pOwner->tSource.AddLast();
        if (pSlot)
        {
            new (pSlot) Ref_140801690(p);
            p = tNew.p;
        }
    }
    if (p->bFlag != bFlag)
        p->bFlag = bFlag;
    sub_0000000140801690(pOwner);
    pResult->p = p;
    return pResult;
}
