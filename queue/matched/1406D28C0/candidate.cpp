// iblis: std:c++17
// places one glyph: where it goes, its colours, and what it advances the pen by
#include <new>
struct IMemory_1406D28C0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Part_1406D28C0
{
    float a[4];                             // 0x00
};
struct Glyph_1406D28C0
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
};
struct Item_1406D28C0
{
    Glyph_1406D28C0 tGlyph;                         // 0x00
    int nX;                                 // 0x0C
    int nY;                                 // 0x10
    Part_1406D28C0 tColor;                          // 0x14
    int nAdvance;                           // 0x24
    int nWide;                              // 0x28
    Part_1406D28C0 tMark;                           // 0x2C
};

struct Vector_1406D28C0
{
    Item_1406D28C0* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_1406D28C0& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void MoveRange(Item_1406D28C0* p, Item_1406D28C0* pEnd, Item_1406D28C0* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1406D28C0(static_cast<Item_1406D28C0&&>(*p));
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1406D28C0* const pNew = static_cast<Item_1406D28C0*>(reinterpret_cast<IMemory_1406D28C0*>((IMemory_1406D28C0**)((char*)&g_0000000141A87F18))->Allocate(nNew * sizeof(Item_1406D28C0), 4));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                reinterpret_cast<IMemory_1406D28C0*>((IMemory_1406D28C0**)((char*)&g_0000000141A87F18))->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(const Item_1406D28C0& tValue);
};

__forceinline void Vector_1406D28C0::PushBack(const Item_1406D28C0& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_1406D28C0* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Item_1406D28C0(pData[nIndex]);
    else
        new (pTo) Item_1406D28C0(tValue);
    ++nSize;
}

struct Range_1406D28C0
{
    unsigned int nFirst;                    // 0x00
    unsigned int nLast;                     // 0x04
    char a08[0x10];                         // 0x08
    Part_1406D28C0 tColor;                          // 0x18
};
struct Box_1406D28C0
{
    void* p00;                              // 0x00
    int nX;                                 // 0x08
    int nY;                                 // 0x0C
    int nWidth;                             // 0x10
};
struct Size_1406D28C0
{
    char a00[0x24];                         // 0x00
    int nBase;                              // 0x24
};
struct Font_1406D28C0
{
    char a00[0x80];                         // 0x00
    Size_1406D28C0* pSize;                          // 0x80
};
struct PlaceGlyph_1406D28C0
{
    Part_1406D28C0& tColor;                         // 0x00
    Range_1406D28C0& tRange;                        // 0x08
    int& nLeft;                             // 0x10
    int& nTop;                              // 0x18
    Font_1406D28C0*& pFont;                         // 0x20
    Vector_1406D28C0*& pItems;                            // 0x28

    void operator()(unsigned long long nAt, const Glyph_1406D28C0& tGlyph, const Box_1406D28C0& tBox, int nPen, int nWide) const;
};

// 0x00000001406D28C0
void PlaceGlyph_1406D28C0::operator()(unsigned long long nAt, const Glyph_1406D28C0& tGlyph, const Box_1406D28C0& tBox, int nPen, int nWide) const
{
    Part_1406D28C0 tMark = {};
    if (nAt >= tRange.nFirst && nAt < tRange.nLast)
        tMark = tRange.tColor;
    Item_1406D28C0 t;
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
