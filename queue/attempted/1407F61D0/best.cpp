extern "C" long _InterlockedIncrement(long volatile* pValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pValue, long nAdd);
#pragma intrinsic(_InterlockedIncrement, _InterlockedExchangeAdd)

// A growable array that keeps its first element inside itself.
struct SmallArray_1407FAA60
{
    struct Element
    {
        unsigned char aData[0x10];
    };
    struct Heap
    {
        Element* pElements;                 // 0x08
        unsigned int nCapacity;             // 0x10
    };

    unsigned int nCountAndFlag;             // 0x00: the top bit is set while the elements are on the heap
    union
    {
        Heap tHeap;                         // 0x08
        unsigned char aInline[1 * sizeof(Element) + 7];
    };

    __forceinline Element* Inline() { return (Element*)(((unsigned long long)aInline + 7) & ~7ull); }
    __forceinline bool IsHeap() const { return (nCountAndFlag & 0x80000000) != 0; }
    __forceinline unsigned int Count() const { return nCountAndFlag & 0x7FFFFFFF; }
    __forceinline Element* Elements() { return (nCountAndFlag & 0x80000000) ? tHeap.pElements : Inline(); }

    bool sub_00000001407FAA60(unsigned int nNew);   // 0x00000001407FAA60
};

// Moves the elements to storage for nNew of them: back inside when they fit, otherwise on the heap.

struct RefCounted_1407F61D0
{
    virtual void Slot0();
    virtual void Destroy();
    volatile long nRefs;                    // 0x08
};
struct Ref_1407F61D0
{
    RefCounted_1407F61D0* p;
    Ref_1407F61D0(RefCounted_1407F61D0* pObject) : p(pObject) { if (p) _InterlockedIncrement(&p->nRefs); }
    Ref_1407F61D0(const Ref_1407F61D0& tOther) : p(tOther.p) { if (p) _InterlockedIncrement(&p->nRefs); }
    ~Ref_1407F61D0() { if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1) p->Destroy(); }
};
struct Use_1407F61D0
{
    Ref_1407F61D0 tObject;                  // 0x00
    int nCount;                             // 0x08
    Use_1407F61D0(const Ref_1407F61D0& tFrom, int nFrom) : tObject(tFrom), nCount(nFrom) {}
};
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Holder_1407F61D0
{
    unsigned char aUnk0[0x18];
    SmallArray_1407FAA60 tUses;             // 0x18
};
extern unsigned int g_0000000141D38140;   // 0x0000000141D38140

inline unsigned int Find_1407F61D0(Holder_1407F61D0* pHolder, RefCounted_1407F61D0* pObject)
{
    for (unsigned int i = 0; i < pHolder->tUses.Count(); ++i)
    {
        if (((Use_1407F61D0*)pHolder->tUses.Elements())[i].tObject.p == pObject)
            return i;
    }
    return 0xFFFFFFFF;
}

inline void PushBack_1407F61D0(Holder_1407F61D0* pHolder, const Use_1407F61D0& tUse)
{
    unsigned int nCount = pHolder->tUses.Count();
    bool bHeap = pHolder->tUses.IsHeap();
    unsigned int nCapacity = 1;
    if (bHeap)
        nCapacity = pHolder->tUses.tHeap.nCapacity;
    if (nCount >= nCapacity)
    {
        unsigned int nNeed = nCount + 1;
        if (nNeed > 1 || bHeap)
        {
            unsigned int nNew = nNeed + 8 + (nNeed >> 1);
            if (nNew < nNeed || !pHolder->tUses.sub_00000001407FAA60(nNew))
                return;
        }
    }
    pHolder->tUses.nCountAndFlag = (pHolder->tUses.nCountAndFlag & 0x80000000) | (nCount + 1);
    new (&((Use_1407F61D0*)pHolder->tUses.Elements())[nCount]) Use_1407F61D0(tUse);
}

// Counts one more use of the object in the holder's list, adding it with a count of 1 when it isn't there.
// 0x00000001407F61D0
void sub_00000001407F61D0(RefCounted_1407F61D0* pObject, Holder_1407F61D0** ppHolder)
{
    Holder_1407F61D0* pHolder = *ppHolder;
    if (!pHolder)
        return;
    unsigned int nIndex = Find_1407F61D0(pHolder, pObject);
    if (nIndex != g_0000000141D38140)
    {
        ++((Use_1407F61D0*)pHolder->tUses.Elements())[nIndex].nCount;
        return;
    }
    PushBack_1407F61D0(pHolder, Use_1407F61D0(Ref_1407F61D0(pObject), 1));
}
