#include <new>

// Constructor of a panel widget subclass: the panel base, then two strings, a style copied from the default and flags.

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

Panel_140603A00* sub_0000000140603A00(Panel_140603A00* pThis, const char* szName, void* pOwner);   // 0x0000000140603A00
extern const void* g_0000000141652C48[];   // 0x0000000141652C48

struct Panel_14060E770 : Panel_140603A00
{
    bool b558;                              // 0x558
    Point_140603A00 tPoint;                 // 0x55C
    void* p568;                             // 0x568
    String_140603A00 tText;                 // 0x570
    void* p598;                             // 0x598
    void* p5A0;                             // 0x5A0
    Style_140603A00 tStyle2;                // 0x5A8
    String_140603A00 tText2;                // 0x800
    bool b828;                              // 0x828
};

// 0x000000014060E770
Panel_14060E770* sub_000000014060E770(Panel_14060E770* pThis, void* szName, void* pOwner)
{
    ((void*)sub_0000000140603A00((Panel_140603A00*)pThis, (const char*)szName, pOwner));
    pThis->b558 = true;
    pThis->tPoint.nX = 0;
    pThis->tPoint.nY = 0;
    pThis->pVtbl = (const void*)g_0000000141652C48;
    pThis->p568 = nullptr;
    new (&pThis->tText) String_140603A00();
    pThis->p598 = nullptr;
    pThis->p5A0 = nullptr;
    pThis->tStyle2 = g_00000001419991D0;
    new (&pThis->tText2) String_140603A00();
    pThis->b828 = true;
    return pThis;
}
