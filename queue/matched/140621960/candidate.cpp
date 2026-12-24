// iblis: std:c++17
// The heap step of std::sort over owning pointers, ordered by the objects' priority at +0x88.
#include <utility>

struct Pool_140620560
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Object_140621960
{
    virtual void Destroy(unsigned int nFlags);
    char pad08[0x80];
    int nPriority;                          // 0x88
};

// An owning pointer: destroys the object in place and gives its memory back to the allocator.
struct Item_140621960
{
    Object_140621960* pObject;              // 0x00

    __forceinline Item_140621960(Item_140621960&& t) : pObject(t.Release()) {}
    __forceinline Object_140621960* Release() { Object_140621960* const p = pObject; pObject = nullptr; return p; }
    __forceinline void Reset(Object_140621960* pNew)
    {
        Object_140621960* const pOld = pObject;
        pObject = pNew;
        if (pOld)
        {
            pOld->Destroy(0);
            reinterpret_cast<Pool_140620560*>((Pool_140620560**)((char*)&g_0000000141998D18))->Free(pOld);
        }
    }
    __forceinline Item_140621960& operator=(Item_140621960&& t) { Reset(t.Release()); return *this; }
};

struct Less_140621960
{
    bool operator()(const Item_140621960& a, const Item_140621960& b) const { return a.pObject->nPriority < b.pObject->nPriority; }
};

// The heap helpers as the older standard library this code was built with wrote them: the hole walks down while its
// first child index is below the bottom.
template <class RanIt, class Diff, class T, class Pr>
inline void PushHeapByIndex_140621960(RanIt pFirst, Diff nHole, Diff nTop, T&& tValue, Pr fnPred)
{
    while (nHole > nTop)
    {
        Diff nIdx = (nHole - 1) >> 1;
        if (!fnPred(*(pFirst + nIdx), tValue))
            break;
        *(pFirst + nHole) = std::move(*(pFirst + nIdx));
        nHole = nIdx;
    }
    *(pFirst + nHole) = std::move(tValue);
}

template <class RanIt, class Diff, class T, class Pr>
void PopHeapHoleByIndex_140621960(RanIt pFirst, Diff nHole, Diff nBottom, T&& tValue, Pr fnPred)
{
    const Diff nTop = nHole;
    Diff nIdx = 2 * nHole + 2;
    for (; nIdx < nBottom; nIdx = 2 * nIdx + 2)
    {
        if (fnPred(*(pFirst + nIdx), *(pFirst + (nIdx - 1))))
            --nIdx;
        *(pFirst + nHole) = std::move(*(pFirst + nIdx));
        nHole = nIdx;
    }
    if (nIdx == nBottom)
    {
        *(pFirst + nHole) = std::move(*(pFirst + (nIdx - 1)));
        nHole = nIdx - 1;
    }
    PushHeapByIndex_140621960(pFirst, nHole, nTop, std::move(tValue), fnPred);
}

// 0x0000000140621960
template void PopHeapHoleByIndex_140621960<Item_140621960*, long long, Item_140621960, Less_140621960>(Item_140621960*, long long, long long, Item_140621960&&, Less_140621960);
