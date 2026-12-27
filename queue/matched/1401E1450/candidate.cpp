extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(union _LARGE_INTEGER* lpPerformanceCount);
union _LARGE_INTEGER { long long QuadPart; };

typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
struct String_14009FF10;
String_14009FF10* sub_000000014009FF10(String_14009FF10* pThis, unsigned long long nPos, unsigned long long nCount, const char* pSrc, unsigned long long nSrc);   // 0x000000014009FF10
void* sub_0000000140084AD0(void* pThis, const char* szFormat, ...);   // 0x0000000140084AD0

inline void ReplaceTail_1401E1450(String_1400357E0& t, unsigned long long nPos, unsigned long long n, const String_1400357E0& r) { sub_000000014009FF10((String_14009FF10*)&t, nPos, n, r.pData, r.nSize); }
struct D2ItemsTxt
{
    unsigned char reserved[286];
    unsigned char width;                    // 0x11E
    unsigned char height;                   // 0x11F
};
struct Record_140214DE0;
Record_140214DE0* sub_0000000140214DE0(unsigned char, unsigned);   // 0x0000000140214DE0
struct Unit
{
    int type;                               // 0x000
    int classId;                            // 0x004
    unsigned char reserved[0x1BD - 8];
    unsigned char tableIndex;               // 0x1BD
};
inline void ItemCells_1401E1450(Unit* pItem, unsigned char* pWidth, unsigned char* pHeight)
{
    if (pItem->type == 4)
    {
        D2ItemsTxt* pRecord = (D2ItemsTxt*)sub_0000000140214DE0(pItem->tableIndex, pItem->classId);
        if (pRecord)
        {
            *pWidth = pRecord->width;
            *pHeight = pRecord->height;
        }
    }
}

namespace
{
struct D2UIPointStrc
{
    int nX;                                            // +0x00
    int nY;                                            // +0x04

    D2UIPointStrc() = default;
    D2UIPointStrc(int nNewX, int nNewY) : nX(nNewX), nY(nNewY) {}
};
struct D2UIRectStrc
{
    D2UIPointStrc tPosition;                           // +0x00
    D2UIPointStrc tSize;                               // +0x08

    D2UIRectStrc() = default;
    D2UIRectStrc(int nX, int nY, int nWidth, int nHeight) : tPosition(nX, nY), tSize(nWidth, nHeight) {}
};
struct D2UIWidgetStrc
{
    char _unk0x00[0x30];
    D2UIWidgetStrc* pParent;                           // +0x30
    char _unk0x38[0x1A];
    bool bFitToParent;                                 // +0x52
    char _unk0x53[0x1D];
    D2UIRectStrc tRect;                                // +0x70
    float fScale;                                      // +0x80

    D2UIRectStrc GetRect() const;
    D2UIPointStrc sub_0000000140154A90() const;
};
// The verified rectangle getter, kept in this unit so the compiler knows which registers it leaves alone, as LTCG did.
// 0x00000001405F8000
__declspec(noinline) D2UIRectStrc D2UIWidgetStrc::GetRect() const
{
    if (bFitToParent)
    {
        const D2UIRectStrc tParentRect = pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return tRect;
}
}
// GetRect, as LTCG inlined it into its callers one level deep.
inline D2UIRectStrc GetRectInlined_1401E1450(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}
struct sub_0000000140154A50_Node
{
    char unk0x00[0x30];
    sub_0000000140154A50_Node* pParent;                // +0x30
    char unk0x38[0x48];
    float fScale;                                      // +0x80
};
// The verified total scale, kept in this unit: a widget's own scale times its parents'.
// 0x0000000140154A50
static __declspec(noinline) float sub_0000000140154A50(sub_0000000140154A50_Node* p)
{
    return (p->pParent ? sub_0000000140154A50(p->pParent) : 1.0f) * p->fScale;
}
// The verified on-screen size getter, kept in this unit.
// 0x0000000140154A90
__declspec(noinline) D2UIPointStrc D2UIWidgetStrc::sub_0000000140154A90() const
{
    const D2UIWidgetStrc* p = this;
    const float fTotal = (p->pParent ? sub_0000000140154A50(reinterpret_cast<sub_0000000140154A50_Node*>(p->pParent)) : 1.0f) * p->fScale;
    const D2UIRectStrc tWidgetRect = GetRectInlined_1401E1450(p);
    const D2UIPointStrc tSize = tWidgetRect.tSize;
    D2UIPointStrc tScaled;
    tScaled.nX = static_cast<int>(tSize.nX * fTotal);
    tScaled.nY = static_cast<int>(tSize.nY * fTotal);
    return static_cast<const D2UIPointStrc&>(tScaled);
}

struct Widget;
struct Point;
void sub_00000001405F84D0(Widget*, Point*);   // 0x00000001405F84D0
// iblis: differs the parameters by the types this unit uses

struct Cell_1401E1450
{
    int x;
    int y;
};
struct Vector_1401E1450
{
    float x;
    float y;
};
// The small window that shows an item's size next to its name.
struct Label_1401E1450
{
    virtual void Slot00();
    virtual void Refresh();                 // slot 1
    virtual void Slot02(); virtual void Slot03(); virtual void Slot04(); virtual void Slot05();
    virtual void Slot06(); virtual void Slot07(); virtual void Slot08();
    virtual void SetVisible(bool bValue);   // slot 9
    virtual void SetEnabled(bool bValue);   // slot 10
    char pad008[0x90 - 0x08];
    int n90;                                // 0x090
    char pad094[0x108 - 0x94];
    String_1400357E0 tText;                 // 0x108
    char pad130[0x145 - 0x130];
    bool bShown;                            // 0x145
    unsigned long long nShownAt;            // 0x148
};
struct Grid_1401E1450
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual D2UIRectStrc RectOf(Cell_1401E1450 tCell);      // 0x78
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22();
    virtual Cell_1401E1450 CellOf(Unit* pItem);             // 0xB8
    virtual Unit* ItemAt(const Cell_1401E1450& tCell);      // 0xC0
    char pad008[0x628 - 0x08];
    int nColumns;                           // 0x628
    int nRows;                              // 0x62C
    char pad630[4];
    Vector_1401E1450 tOffset;               // 0x634
    char pad63C[4];
    String_1400357E0 tName;                 // 0x640
    char pad668[0x6D0 - 0x668];
    String_1400357E0 tSize;                 // 0x6D0

    void ShowLabel(Label_1401E1450* pLabel, void* pUnused, Unit* pItem);
};

inline unsigned long long Now_1401E1450()
{
    _LARGE_INTEGER li;
    QueryPerformanceCounter(&li);
    unsigned long long nCount = li.QuadPart;
    unsigned long long nFrequency = g_0000000141C2D860();
    unsigned long long nWhole = nCount / nFrequency;
    unsigned long long nPart = nCount % nFrequency;
    return nWhole * 1000000000 + nPart * 1000000000 / nFrequency;
}
inline D2UIPointStrc ScreenSize_1401E1450(Label_1401E1450* pLabel) { return reinterpret_cast<D2UIWidgetStrc*>(pLabel)->sub_0000000140154A90(); }
inline void MoveTo_1401E1450(Label_1401E1450* pLabel, const D2UIPointStrc& tPlace) { sub_00000001405F84D0((Widget*)pLabel, (Point*)&tPlace); }

// Shows the label in the middle of the cells an item takes up, with the item's size as its text; hides it without an item.
// 0x00000001401E1450
void Grid_1401E1450::ShowLabel(Label_1401E1450* pLabel, void* pUnused, Unit* pItem)
{
    if (pItem)
    {
        const Cell_1401E1450 tCell = CellOf(pItem);
        if (tCell.x >= nColumns || tCell.y >= nRows || ItemAt(tCell) != pItem)
            return;
        D2UIRectStrc tRect = RectOf(tCell);
        unsigned char nWidth;
        unsigned char nHeight;
        ItemCells_1401E1450(pItem, &nWidth, &nHeight);
        {
            String_1400357E0 tOld = pLabel->tText;
            sub_0000000140084AD0(&tName, "%s", tOld.pData);
        }
        sub_0000000140084AD0(&tSize, "%dx%d", nWidth, nHeight);
        ReplaceTail_1401E1450(tName, tName.nSize - tSize.nSize, tSize.nSize, tSize);
        pLabel->tText.assign(tName.pData, tName.nSize);
        pLabel->Refresh();
        const int nX = tRect.tPosition.nX += (int)((nWidth * tRect.tSize.nX - reinterpret_cast<D2UIWidgetStrc*>(pLabel)->sub_0000000140154A90().nX) * 0.5f + tOffset.x);
        const int nY = tRect.tPosition.nY += (int)((nHeight * tRect.tSize.nY - reinterpret_cast<D2UIWidgetStrc*>(pLabel)->sub_0000000140154A90().nY) * 0.5f + tOffset.y);
        MoveTo_1401E1450(pLabel, D2UIPointStrc(nX, nY));
        pLabel->n90 = 0;
        pLabel->SetVisible(true);
        pLabel->SetEnabled(true);
        if (!pLabel->bShown)
            pLabel->nShownAt = Now_1401E1450();
        pLabel->bShown = true;
    }
    else
    {
        pLabel->SetVisible(false);
        pLabel->SetEnabled(false);
        pLabel->bShown = false;
    }
}
