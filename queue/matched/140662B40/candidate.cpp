// iblis: std:c++17
// places one glyph: where it goes, its colours, and what it advances the pen by
#include <new>
struct IMemory_140662B40
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Part_140662B40
{
    float a[4];                             // 0x00
};
struct Glyph_140662B40
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
};
struct Item_140662B40
{
    Glyph_140662B40 tGlyph;                         // 0x00
    int nX;                                 // 0x0C
    int nY;                                 // 0x10
    Part_140662B40 tColor;                          // 0x14
    int nAdvance;                           // 0x24
    int nWide;                              // 0x28
    Part_140662B40 tMark;                           // 0x2C
};

struct Vector_140662B40
{
    Item_140662B40* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_140662B40& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void MoveRange(Item_140662B40* p, Item_140662B40* pEnd, Item_140662B40* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_140662B40(static_cast<Item_140662B40&&>(*p));
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_140662B40* const pNew = static_cast<Item_140662B40*>(reinterpret_cast<IMemory_140662B40*>((IMemory_140662B40**)((char*)&g_0000000141998D18))->Allocate(nNew * sizeof(Item_140662B40), 4));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                reinterpret_cast<IMemory_140662B40*>((IMemory_140662B40**)((char*)&g_0000000141998D18))->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(const Item_140662B40& tValue);
};

__forceinline void Vector_140662B40::PushBack(const Item_140662B40& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_140662B40* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Item_140662B40(pData[nIndex]);
    else
        new (pTo) Item_140662B40(tValue);
    ++nSize;
}

struct Range_140662B40
{
    unsigned int nFirst;                    // 0x00
    unsigned int nLast;                     // 0x04
    char a08[0x10];                         // 0x08
    Part_140662B40 tColor;                          // 0x18
};
struct Box_140662B40
{
    void* p00;                              // 0x00
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
    int nWidth;                             // 0x10
};
struct Size_140662B40
{
    char a00[0x24];                         // 0x00
    int nBase;                              // 0x24
};
struct Font_140662B40
{
    char a00[0x80];                         // 0x00
    Size_140662B40* pSize;                          // 0x80
};
struct PlaceGlyph_140662B40
{
    Part_140662B40& tColor;                         // 0x00
    Range_140662B40& tRange;                        // 0x08
    int& nLeft;                             // 0x10
    int& nTop;                              // 0x18
    Font_140662B40*& pFont;                         // 0x20
    Vector_140662B40*& pItems;                            // 0x28

    void operator()(unsigned long long nAt, const Glyph_140662B40& tGlyph, const Box_140662B40& tBox, int nPen, int nWide) const;
};

// 0x0000000140662B40
void PlaceGlyph_140662B40::operator()(unsigned long long nAt, const Glyph_140662B40& tGlyph, const Box_140662B40& tBox, int nPen, int nWide) const
{
    Part_140662B40 tMark = {};
    if (nAt >= tRange.nFirst && nAt < tRange.nLast)
        tMark = tRange.tColor;
    Item_140662B40 t;
    t.tGlyph = tGlyph;
    const int nStart = nLeft;
    t.nX = (nWide - tBox.nWidth) / 2 + tBox.nX + nStart + nPen;
    t.nY = pFont->pSize->nBase + nTop - tBox.nY;
    t.tColor = tColor;
    t.nAdvance = nStart + nPen;
    t.nWide = nWide;
    t.tMark = tMark;
    pItems->PushBack(t);
}
