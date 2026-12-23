// iblis: std:c++17
// The heap step of std::sort over owning pointers, ordered by the objects' priority at +0x88.
#include <utility>

struct Pool_140690080
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18
// iblis: differs the same global, seen through the types this unit names

struct Object_1406914F0
{
    virtual void Destroy(unsigned int nFlags);
    char pad08[0x80];
    int nPriority;                          // 0x88
};

// An owning pointer: destroys the object in place and gives its memory back to the allocator.
struct Item_1406914F0
{
    Object_1406914F0* pObject;              // 0x00

    __forceinline Item_1406914F0(Item_1406914F0&& t) : pObject(t.Release()) {}
    __forceinline Object_1406914F0* Release() { Object_1406914F0* const p = pObject; pObject = nullptr; return p; }
    __forceinline void Reset(Object_1406914F0* pNew)
    {
        Object_1406914F0* const pOld = pObject;
        pObject = pNew;
        if (pOld)
        {
            pOld->Destroy(0);
            reinterpret_cast<Pool_140690080*>((Pool_140690080**)g_0000000141A87F18)->Free(pOld);
        }
    }
    __forceinline Item_1406914F0& operator=(Item_1406914F0&& t) { Reset(t.Release()); return *this; }
};

struct Less_1406914F0
{
    bool operator()(const Item_1406914F0& a, const Item_1406914F0& b) const { return a.pObject->nPriority < b.pObject->nPriority; }
};

// The heap helpers as the older standard library this code was built with wrote them: the hole walks down while its
// first child index is below the bottom.
template <class RanIt, class Diff, class T, class Pr>
inline void PushHeapByIndex_1406914F0(RanIt pFirst, Diff nHole, Diff nTop, T&& tValue, Pr fnPred)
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
void PopHeapHoleByIndex_1406914F0(RanIt pFirst, Diff nHole, Diff nBottom, T&& tValue, Pr fnPred)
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
    PushHeapByIndex_1406914F0(pFirst, nHole, nTop, std::move(tValue), fnPred);
}

// 0x00000001406914F0
template void PopHeapHoleByIndex_1406914F0<Item_1406914F0*, long long, Item_1406914F0, Less_1406914F0>(Item_1406914F0*, long long, long long, Item_1406914F0&&, Less_1406914F0);
