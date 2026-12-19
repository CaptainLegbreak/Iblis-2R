// Erases an element from an unordered array by moving the last element into its place, then drops the last
// element's reference. Returns the erased position.
#include <intrin.h>

struct RefCount_0000000140928E50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Destroy();                 // +0x18
    long n08;                               // 0x08
    long volatile nRefs;                    // 0x0C
};

struct Ref_0000000140928E50
{
    void* pObject;                          // 0x00
    RefCount_0000000140928E50* pCount;      // 0x08

    __forceinline Ref_0000000140928E50& operator=(Ref_0000000140928E50&& tOther)
    {
        void* pNewObject = tOther.pObject;
        RefCount_0000000140928E50* pNewCount = tOther.pCount;
        tOther.pCount = 0;
        RefCount_0000000140928E50* pOld = pCount;
        pObject = pNewObject;
        pCount = pNewCount;
        if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
            pOld->Destroy();
        return *this;
    }
    __forceinline ~Ref_0000000140928E50()
    {
        RefCount_0000000140928E50* p = pCount;
        if (p)
        {
            long nRefs = _InterlockedExchangeAdd(&p->nRefs, -1);
            if (nRefs - 1 == 0)
                p->Destroy();
        }
    }
};

struct Pair_0000000140928E50
{
    float x;
    float y;
};

struct Box_0000000140928E50
{
    float a[8];
};

struct Element_0000000140928E50
{
    Ref_0000000140928E50 tRef;              // 0x00
    int n10;                                // 0x10
    bool b14;                               // 0x14
    bool b15;                               // 0x15
    Box_0000000140928E50 tBox;              // 0x18
    Pair_0000000140928E50 t38;              // 0x38

    __forceinline Element_0000000140928E50& operator=(Element_0000000140928E50&& tOther)
    {
        tRef = static_cast<Ref_0000000140928E50&&>(tOther.tRef);
        n10 = tOther.n10;
        b14 = tOther.b14;
        b15 = tOther.b15;
        tBox = tOther.tBox;
        t38 = tOther.t38;
        return *this;
    }
};

struct Array_0000000140928E50
{
    Element_0000000140928E50* pData;        // 0x00
    unsigned long long nSize;               // 0x08
};

// 0x0000000140928E50
Element_0000000140928E50* sub_0000000140928E50(Array_0000000140928E50* pArray, Element_0000000140928E50* pWhere)
{
    Element_0000000140928E50* pLast = pArray->pData + pArray->nSize - 1;
    if (pWhere != pLast)
        *pWhere = static_cast<Element_0000000140928E50&&>(*pLast);
    --pArray->nSize;
    pLast->~Element_0000000140928E50();
    return pWhere;
}
