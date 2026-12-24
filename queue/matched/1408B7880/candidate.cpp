// Erases an element from an unordered array by moving the last element into its place, then drops the last
// element's reference. Returns the erased position.
#include <intrin.h>

struct RefCount_00000001408B7880
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Destroy();                 // +0x18
    long n08;                               // 0x08
    long volatile nRefs;                    // 0x0C
};

struct Ref_00000001408B7880
{
    void* pObject;                          // 0x00
    RefCount_00000001408B7880* pCount;      // 0x08

    __forceinline Ref_00000001408B7880& operator=(Ref_00000001408B7880&& tOther)
    {
        void* pNewObject = tOther.pObject;
        RefCount_00000001408B7880* pNewCount = tOther.pCount;
        tOther.pCount = 0;
        RefCount_00000001408B7880* pOld = pCount;
        pObject = pNewObject;
        pCount = pNewCount;
        if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
            pOld->Destroy();
        return *this;
    }
    __forceinline ~Ref_00000001408B7880()
    {
        RefCount_00000001408B7880* p = pCount;
        if (p)
        {
            long nRefs = _InterlockedExchangeAdd(&p->nRefs, -1);
            if (nRefs - 1 == 0)
                p->Destroy();
        }
    }
};

struct Pair_00000001408B7880
{
    float x;
    float y;
};

struct Box_00000001408B7880
{
    float a[8];
};

struct Element_00000001408B7880
{
    Ref_00000001408B7880 tRef;              // 0x00
    int n10;                                // 0x10
    bool b14;                               // 0x14
    bool b15;                               // 0x15
    Box_00000001408B7880 tBox;              // 0x18
    Pair_00000001408B7880 t38;              // 0x38

    __forceinline Element_00000001408B7880& operator=(Element_00000001408B7880&& tOther)
    {
        tRef = static_cast<Ref_00000001408B7880&&>(tOther.tRef);
        n10 = tOther.n10;
        b14 = tOther.b14;
        b15 = tOther.b15;
        tBox = tOther.tBox;
        t38 = tOther.t38;
        return *this;
    }
};

struct Array_00000001408B7880
{
    Element_00000001408B7880* pData;        // 0x00
    unsigned long long nSize;               // 0x08
};

// 0x00000001408B7880
Element_00000001408B7880* sub_00000001408B7880(Array_00000001408B7880* pArray, Element_00000001408B7880* pWhere)
{
    Element_00000001408B7880* pLast = pArray->pData + pArray->nSize - 1;
    if (pWhere != pLast)
        *pWhere = static_cast<Element_00000001408B7880&&>(*pLast);
    --pArray->nSize;
    pLast->~Element_00000001408B7880();
    return pWhere;
}
