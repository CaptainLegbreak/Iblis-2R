extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void* __cdecl memset(void*, int, unsigned long long);
#pragma intrinsic(memset)
#include <new>

// Panel widget constructor: builds the base widget, sets up its strings, entries and style, then finds the nearest
// owner that is a panel.

struct Widget_140603A00;

struct EnumType_0000000140122310
{
    char aUnknown000[0x10];
    EnumType_0000000140122310* pBase;    // 0x10
};

struct Object_1405F75A0
{
    const void* pVtbl;                      // 0x00
    char aName[0x28];                       // 0x08
    Widget_140603A00* pOwner;               // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    void* p48;                              // 0x48
    bool b50;                               // 0x50
    bool b51;                               // 0x51
    bool b52;                               // 0x52
    void* p58;                              // 0x58
    void* p60;                              // 0x60
    void* p68;                              // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    float f80;                              // 0x80
};

struct Widget_140603A00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual EnumType_0000000140122310* GetType();
    char aUnknown008[0x28];
    Widget_140603A00* pOwner;               // 0x30
};

Object_1405F75A0* sub_00000001405F75A0(Object_1405F75A0* pThis, const char* szName, void* pOwner);   // 0x00000001405F75A0
EnumType_0000000140122310* sub_00000001405FE8A0();   // 0x00000001405FE8A0

struct InlineString16
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[16];
    InlineString16();   // 0x000000014005EDF0
};

struct String_140603A00
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[16];

    String_140603A00() : pData(aInline), nSize(0), nCapacity(15 | 0x8000000000000000ull)
    {
        pData[0] = 0;
    }
};

struct Style_140603A00
{
    char aData[0x258];
};

struct NamedString_140603A00
{
    int nId;
    String_140603A00 tText;
};

struct Entry_140603A00
{
    bool bEnabled;
    int nIndex;
    String_140603A00 tText;

    Entry_140603A00(int nEntry) : bEnabled(false), nIndex(nEntry) {}
};

struct SizedEntry_140603A00
{
    bool bEnabled;
    int nIndex;
    int nSize;
    String_140603A00 tText;

    SizedEntry_140603A00(int nEntry, int nEntrySize) : bEnabled(false), nIndex(nEntry), nSize(nEntrySize) {}
};

struct Point_140603A00
{
    int nX;
    int nY;
};

struct Bounds_140603A00
{
    int n00;
    int n04 = 0;
    int n08 = 0;
    int n0C = 0;
};

extern const void* g_00000001416523F8[];   // 0x00000001416523F8
extern Style_140603A00 g_00000001419991D0;   // 0x00000001419991D0

struct Panel_140603A00 : Object_1405F75A0
{
    String_140603A00 tTitle;                  // 0x88
    Style_140603A00 tStyle;                 // 0xB0
    NamedString_140603A00 tLabel;           // 0x308
    String_140603A00 tTooltip;                // 0x338
    Entry_140603A00 tEntry0;                // 0x360
    Entry_140603A00 tEntry1;                // 0x390
    Entry_140603A00 tEntry2;                // 0x3C0
    Entry_140603A00 tEntry3;                // 0x3F0
    Entry_140603A00 tEntry4;                // 0x420
    SizedEntry_140603A00 tEntry5;           // 0x450
    InlineString16 aStrings[4];             // 0x488
    int n528;                               // 0x528
    Point_140603A00 tPoint;                 // 0x52C
    Bounds_140603A00 tBounds;               // 0x534
    int n544;                               // 0x544
    int n548;                               // 0x548
    Widget_140603A00* pPanel;               // 0x550
};

inline bool IsPanel_140603A00(Widget_140603A00* pWidget, EnumType_0000000140122310* pWanted)
{
    for (EnumType_0000000140122310* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

// 0x0000000140603A00
Panel_140603A00* sub_0000000140603A00(Panel_140603A00* pThis, const char* szName, void* pOwner)
{
    sub_00000001405F75A0(pThis, szName, pOwner);
    pThis->pVtbl = (const void*)g_00000001416523F8;
    new (&pThis->tTitle) String_140603A00();
    pThis->tStyle = g_00000001419991D0;
    pThis->tLabel.nId = 0;
    new (&pThis->tLabel.tText) String_140603A00();
    new (&pThis->tTooltip) String_140603A00();
    new (&pThis->tEntry0) Entry_140603A00(0);
    new (&pThis->tEntry1) Entry_140603A00(1);
    new (&pThis->tEntry2) Entry_140603A00(2);
    new (&pThis->tEntry3) Entry_140603A00(3);
    new (&pThis->tEntry4) Entry_140603A00(4);
    new (&pThis->tEntry5) SizedEntry_140603A00(5, 0x100);
    new (pThis->aStrings) InlineString16[4];
    pThis->n528 = 0;
    _ReadWriteBarrier();
    new (&pThis->tPoint) Point_140603A00();
    _ReadWriteBarrier();
    memset(&pThis->tBounds, 0, sizeof(pThis->tBounds));
    _ReadWriteBarrier();
    Widget_140603A00* pWidget = pThis->pOwner;
    pThis->tBounds.n04 = 0;
    pThis->tBounds.n08 = 0;
    pThis->tBounds.n0C = 0;
    pThis->n544 = 0;
    pThis->pPanel = nullptr;
    pThis->n548 = 0;

    for (;;)
    {
        if (pWidget && IsPanel_140603A00(pWidget, sub_00000001405FE8A0()))
            break;
        pWidget = pWidget->pOwner;
    }
    pThis->pPanel = pWidget;
    return pThis;
}
