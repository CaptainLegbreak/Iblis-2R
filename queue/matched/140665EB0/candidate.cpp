// iblis: std:c++17
#include <new>

struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Element_140665EB0
{
    int aData[15];
};

// A growable array; the top bit of the capacity word marks storage it does not own.
struct Array_140665EB0
{
    Element_140665EB0* pData;           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};

struct MoveIterator_140665EB0
{
    Element_140665EB0* p;
    MoveIterator_140665EB0(Element_140665EB0* pItem) : p(pItem) {}
    Element_140665EB0&& operator*() const { return (Element_140665EB0&&)*p; }
    MoveIterator_140665EB0& operator++() { ++p; return *this; }
    bool operator!=(const MoveIterator_140665EB0& t) const { return p != t.p; }
    long long operator-(const MoveIterator_140665EB0& t) const { return p - t.p; }
};

inline void CopyRange(MoveIterator_140665EB0 tBegin, MoveIterator_140665EB0 tEnd, Element_140665EB0* pDest)
{
    for (; tBegin != tEnd; ++pDest, ++tBegin)
        new (pDest) Element_140665EB0(*tBegin);
}

inline void Assign(Array_140665EB0* pThis, MoveIterator_140665EB0 tBegin, MoveIterator_140665EB0 tEnd)
{
    unsigned long long nCount = tEnd - tBegin;
    if (nCount > pThis->nCapacity || !pThis->bNotOwned)
    {
        pThis->pData = (Element_140665EB0*)reinterpret_cast<IAllocator_0000000141527E90*>((char*)&g_0000000141998D18)->Alloc(nCount * sizeof(Element_140665EB0), 4);
        pThis->bNotOwned = 0;
        pThis->nCapacity = nCount;
    }
    CopyRange(tBegin, tEnd, pThis->pData);
    pThis->nSize = nCount;
}

// Moves the other array into this one: takes its storage when it owns it, or moves the elements over one by one.
// 0x0000000140665EB0
void sub_0000000140665EB0(Array_140665EB0* pThis, Array_140665EB0* pOther)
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
    Assign(pThis, MoveIterator_140665EB0(pOther->pData), MoveIterator_140665EB0(pOther->pData + pOther->nSize));
}
