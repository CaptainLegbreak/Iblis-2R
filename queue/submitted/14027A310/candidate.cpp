#include <utility>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Element_14027DE10
{
    unsigned long long aWords[7];
};
struct Array_14027DE10;
void sub_000000014027DE10(Array_14027DE10* pThis, Array_14027DE10* pOther);   // 0x000000014027DE10

// An array that may live in a buffer of its owner; the capacity's top bit says that it doesn't own its storage.
struct Array_14027DE10
{
    Element_14027DE10* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline void Free()
    {
        if (!bNotOwned)
        {
            Element_14027DE10* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
            pData = nullptr;
        }
    }
    __forceinline ~Array_14027DE10() { Free(); }
    __forceinline Array_14027DE10& operator=(Array_14027DE10&& tOther)
    {
        if (this != &tOther)
        {
            Free();
            sub_000000014027DE10(this, &tOther);
        }
        return *this;
    }
};
// One kind of thing and up to fifteen of its entries kept in place.
struct Group_14027A310
{
    int nKind;                              // 0x00
    Array_14027DE10 tEntries;               // 0x08
    Element_14027DE10 aInline[15];          // 0x20

    __forceinline Group_14027A310& operator=(Group_14027A310&& tOther)
    {
        nKind = tOther.nKind;
        tEntries = std::move(tOther.tEntries);
        return *this;
    }
};
struct Groups_14027A310
{
    Group_14027A310* pData;                 // 0x00
    unsigned long long nSize;               // 0x08

    Group_14027A310* begin() { return pData; }
    Group_14027A310* end() { return pData + nSize; }
    void clear()
    {
        for (Group_14027A310* p = pData, *pLast = pData + nSize; p != pLast; ++p)
            p->~Group_14027A310();
        nSize = 0;
    }
    __forceinline Group_14027A310* erase(Group_14027A310* pFirst, Group_14027A310* pLast)
    {
        if (pFirst != pLast)
        {
            Group_14027A310* pDest = pFirst;
            for (Group_14027A310 *pSource = pLast, *pEnd = end(); pSource != pEnd; ++pSource, ++pDest)
                *pDest = std::move(*pSource);
            for (Group_14027A310 *p = pDest, *pEnd2 = end(); p != pEnd2; ++p)
                p->~Group_14027A310();
            nSize = pDest - pData;
        }
        return pFirst;
    }
};
struct Arg3_14027A310;
struct Arg4_14027A310;
// What decides whether a group goes: it holds on to every argument, the removed groups' list included.
struct Decide_14027A310
{
    Arg3_14027A310* pArg3;                  // 0x00
    Arg4_14027A310* pArg4;                  // 0x08
    void** ppArg6;                          // 0x10
    void** ppArg5;                          // 0x18
    Groups_14027A310* pTaken;               // 0x20

    bool operator()(Group_14027A310& tGroup) const;   // 0x000000014027A5B0
};
template <typename Decide>
__forceinline Group_14027A310* RemoveIf(Group_14027A310* pFirst, Group_14027A310* pLast, const Decide& fnDecide)
{
    while (pFirst != pLast)
    {
        Group_14027A310* pNext = pFirst + 1;
        if (fnDecide(*pFirst))
        {
            for (; pNext != pLast; ++pNext)
            {
                if (!fnDecide(*pNext))
                    *pFirst++ = std::move(*pNext);
            }
            return pFirst;
        }
        pFirst = pNext;
    }
    return pFirst;
}
template <typename Decide>
__forceinline void EraseIf(Groups_14027A310& tGroups, Decide fnDecide)
{
    Group_14027A310* pEnd = tGroups.end();
    tGroups.erase(RemoveIf(tGroups.begin(), pEnd, fnDecide), pEnd);
}

// Moves out of a list the groups that the arguments choose.
// 0x000000014027A310
void sub_000000014027A310(Groups_14027A310* pGroups, Groups_14027A310* pTaken, Arg3_14027A310* pArg3, Arg4_14027A310* pArg4, void* pArg5, void* pArg6)
{
    Decide_14027A310 fnDecide = { pArg3, pArg4, &pArg6, &pArg5, pTaken };
    pTaken->clear();
    EraseIf(*pGroups, fnDecide);
}
