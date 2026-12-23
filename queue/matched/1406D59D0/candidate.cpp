// iblis: std:c++17
#include <new>

struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Element_1406D59D0
{
    unsigned long long aData[2];
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_1406D59D0
{
    Element_1406D59D0* pData;           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct MoveIterator_1406D59D0
{
    Element_1406D59D0* p;
    MoveIterator_1406D59D0(Element_1406D59D0* pItem) : p(pItem) {}
    Element_1406D59D0&& operator*() const { return (Element_1406D59D0&&)*p; }
    MoveIterator_1406D59D0& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_1406D59D0& t) const { return p != t.p; }
    long long operator-(const MoveIterator_1406D59D0& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_1406D59D0 tBegin, MoveIterator_1406D59D0 tEnd, Element_1406D59D0* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_1406D59D0(*tBegin);
}

inline void Assign(Array_1406D59D0* pThis, MoveIterator_1406D59D0 tBegin, MoveIterator_1406D59D0 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        pThis->pData = (Element_1406D59D0*)reinterpret_cast<IAllocator_00000001415B6610*>((char*)&g_0000000141A87F18)->Alloc(nCount * sizeof(Element_1406D59D0), 8);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Moves the other array into this one: takes its storage when it owns it, or moves the elements over one by one.
// 0x00000001406D59D0
void sub_00000001406D59D0(Array_1406D59D0* pThis, Array_1406D59D0* pOther)
{
    if (!pOther->bNotOwned)
    {
        pThis->pData = pOther->pData;
        pThis->bNotOwned = 0;
        pThis->nSize = pOther->nSize;
        pThis->nCapacity = pOther->nCapacity;
        pOther->pData = nullptr;
        pOther->nSize = 0;
        pOther->nCapacity = 0;
        return;
    }
    pThis->nSize = 0;
    Assign(pThis, MoveIterator_1406D59D0(pOther->pData), MoveIterator_1406D59D0(pOther->pData + pOther->nSize));
}
