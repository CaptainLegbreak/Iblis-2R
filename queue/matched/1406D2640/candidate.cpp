// iblis: std:c++17
// ends the line: notes where the next one starts and how far in, and moves the pen
#include <new>
struct IMemory_1406D2640
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Item_1406D2640
{
    unsigned long long nStart;              // 0x00
    int nIndent;                            // 0x08
};

struct Vector_1406D2640
{
    Item_1406D2640* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    __forceinline Item_1406D2640& operator[](unsigned long long n) { return pData[n]; }
    static __forceinline void MoveRange(Item_1406D2640* p, Item_1406D2640* pEnd, Item_1406D2640* pTo)
    {
        for (; p != pEnd; ++p, ++pTo)
            new (pTo) Item_1406D2640(static_cast<Item_1406D2640&&>(*p));
    }
    __forceinline void Reserve(unsigned long long nWanted)
    {
        if (nWanted > nCapacity)
        {
            unsigned long long nNew = nCapacity + nCapacity / 2;
            if (nNew < nWanted)
                nNew = nWanted;
            nCapacity = nNew;
            Item_1406D2640* const pNew = static_cast<Item_1406D2640*>(reinterpret_cast<IMemory_1406D2640*>((IMemory_1406D2640**)((char*)&g_0000000141A87F18))->Allocate(nNew * sizeof(Item_1406D2640), 8));
            MoveRange(pData, pData + nSize, pNew);
            if (!bNotOwned)
            {
                void* const pMemory = pData;
                reinterpret_cast<IMemory_1406D2640*>((IMemory_1406D2640**)((char*)&g_0000000141A87F18))->Free(pMemory);
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    __forceinline void PushBack(const Item_1406D2640& tValue);
};

__forceinline void Vector_1406D2640::PushBack(const Item_1406D2640& tValue)
{
    const unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        Reserve(nCapacity + 1);
    Item_1406D2640* const pTo = pData + nSize;
    if (nIndex < nSize)
        new (pTo) Item_1406D2640(pData[nIndex]);
    else
        new (pTo) Item_1406D2640(tValue);
    ++nSize;
}

struct Layout_1406D2640
{
    void* p0000;                            // 0x0000
    unsigned long long nLength;             // 0x0008
    char a0010[0x1E08];                     // 0x0010
    Vector_1406D2640 tLines;                              // 0x1E18
    char a1E30[0x800];                      // 0x1E30
    int nWidest;                            // 0x2630
    int nTall;                              // 0x2634
};
struct Style_1406D2640
{
    char a00[0x28];                         // 0x00
    int nAlign;                             // 0x28
};
struct Mode_1406D2640
{
    int nKind;                              // 0x00
    char a04[8];                            // 0x04
    bool b0C;                               // 0x0C
};
struct EndLine_1406D2640
{
    Layout_1406D2640*& pLayout;                     // 0x00
    Style_1406D2640*& pStyle;                       // 0x08
    int& nWidth;                            // 0x10
    int& nLine;                             // 0x18
    Mode_1406D2640& tMode;                          // 0x20
    int& nLines;                            // 0x28
    int& nPen;                              // 0x30
    int& nHeight;                           // 0x38
    bool& bEnded;                           // 0x40

    void operator()(bool bDown) const;
};
static __forceinline const int& Larger(const int& a, const int& b) { return a > b ? a : b; }
extern "C" int abs(int n);

// 0x00000001406D2640
void EndLine_1406D2640::operator()(bool bDown) const
{
    Item_1406D2640 tLine;
    tLine.nStart = pLayout->nLength;
    const int nAlign = pStyle->nAlign;
    if (!nAlign)
        tLine.nIndent = 0;
    else if (nAlign == 2)
        tLine.nIndent = nWidth - nLine;
    else
        tLine.nIndent = (nWidth - nLine) / 2;
    pLayout->tLines.PushBack(tLine);
    Layout_1406D2640* const p = pLayout;
    p->nWidest = Larger(nLine, p->nWidest);
    nLine = 0;
    if (tMode.nKind == 2)
    {
        int nCount;
        if (tMode.b0C && (nCount = nLines) > 0)
        {
            const int nStep = nHeight;
            const int nWas = nPen;
            if (bDown)
                nPen = nWas + nStep;
            else
                nPen = nWas - (nCount + 1) * nStep;
        }
        else
            nPen -= nHeight;
    }
    else
        nPen += nHeight;
    pLayout->nTall = abs(nPen);
    bEnded = true;
}
