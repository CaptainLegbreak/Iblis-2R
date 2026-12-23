#include <new>

// Constructor of a panel widget subclass: the panel base, then two strings, a style copied from the default and flags.

struct Widget_1406732B0;

struct EnumType_000000014014D5A0
{
    char aUnknown000[0x10];
    EnumType_000000014014D5A0* pBase;    // 0x10
};

struct Object_140666EE0
{
    const void* pVtbl;                      // 0x00
    char aName[0x28];                       // 0x08
    Widget_1406732B0* pOwner;               // 0x30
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

struct Widget_1406732B0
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
    virtual EnumType_000000014014D5A0* GetType();
    char aUnknown008[0x28];
    Widget_1406732B0* pOwner;               // 0x30
};


struct InlineString16
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[16];
    InlineString16();   // 0x000000014005EF60
};

struct String_1406732B0
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[16];

    String_1406732B0() : pData(aInline), nSize(0), nCapacity(15 | 0x8000000000000000ull)
    {
        pData[0] = 0;
    }
};

struct Style_1406732B0
{
    char aData[0x258];
};

struct NamedString_1406732B0
{
    int nId;
    String_1406732B0 tText;
};

struct Entry_1406732B0
{
    bool bEnabled;
    int nIndex;
    String_1406732B0 tText;

    Entry_1406732B0(int nEntry) : bEnabled(false), nIndex(nEntry) {}
};

struct SizedEntry_1406732B0
{
    bool bEnabled;
    int nIndex;
    int nSize;
    String_1406732B0 tText;

    SizedEntry_1406732B0(int nEntry, int nEntrySize) : bEnabled(false), nIndex(nEntry), nSize(nEntrySize) {}
};

struct Point_1406732B0
{
    int nX;
    int nY;
};

struct Bounds_1406732B0
{
    int n00;
    int n04 = 0;
    int n08 = 0;
    int n0C = 0;
};

extern Style_1406732B0 g_0000000141A883D0;   // 0x0000000141A883D0

struct Panel_1406732B0 : Object_140666EE0
{
    String_1406732B0 tTitle;                  // 0x88
    Style_1406732B0 tStyle;                 // 0xB0
    NamedString_1406732B0 tLabel;           // 0x308
    String_1406732B0 tTooltip;                // 0x338
    Entry_1406732B0 tEntry0;                // 0x360
    Entry_1406732B0 tEntry1;                // 0x390
    Entry_1406732B0 tEntry2;                // 0x3C0
    Entry_1406732B0 tEntry3;                // 0x3F0
    Entry_1406732B0 tEntry4;                // 0x420
    SizedEntry_1406732B0 tEntry5;           // 0x450
    InlineString16 aStrings[4];             // 0x488
    int n528;                               // 0x528
    Point_1406732B0 tPoint;                 // 0x52C
    Bounds_1406732B0 tBounds;               // 0x534
    int n544;                               // 0x544
    int n548;                               // 0x548
    Widget_1406732B0* pPanel;               // 0x550
};

Panel_1406732B0* sub_00000001406732B0(Panel_1406732B0* pThis, const char* szName, void* pOwner);   // 0x00000001406732B0
extern const void* g_000000014173F908[];   // 0x000000014173F908

struct Panel_14067E100 : Panel_1406732B0
{
    bool b558;                              // 0x558
    Point_1406732B0 tPoint;                 // 0x55C
    void* p568;                             // 0x568
    String_1406732B0 tText;                 // 0x570
    void* p598;                             // 0x598
    void* p5A0;                             // 0x5A0
    Style_1406732B0 tStyle2;                // 0x5A8
    String_1406732B0 tText2;                // 0x800
    bool b828;                              // 0x828
};

// 0x000000014067E100
Panel_14067E100* sub_000000014067E100(Panel_14067E100* pThis, void* szName, void* pOwner)
{
    ((void*)sub_00000001406732B0((Panel_1406732B0*)pThis, (const char*)szName, pOwner));
    pThis->b558 = true;
    pThis->tPoint.nX = 0;
    pThis->tPoint.nY = 0;
    pThis->pVtbl = (const void*)g_000000014173F908;
    pThis->p568 = nullptr;
    new (&pThis->tText) String_1406732B0();
    pThis->p598 = nullptr;
    pThis->p5A0 = nullptr;
    pThis->tStyle2 = g_0000000141A883D0;
    new (&pThis->tText2) String_1406732B0();
    pThis->b828 = true;
    return pThis;
}
