#include <cstring>

struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct StringView_1401A9400
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70

inline unsigned long long Length_140CCB130(const char* psz)
{
    if (*psz)
        return strlen(psz);
    return 0;
}

struct WidgetType {
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Widget {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual WidgetType* type() = 0;
};
namespace Panel { Widget* UI_FindDescendantByName(Widget*, const char*); } // 0x1405F7CC0
WidgetType* sub_0000000140600220(); // 0x140600220
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.
void sub_00000001406013D0(Widget* pWidget, int nIndex, const String_1400357E0& tText);   // 0x00000001406013D0
// iblis: differs the string by reference and by pointer is the same argument, seen through the types this unit names
void sub_00000001406016E0(Widget* pWidget, int nIndex);   // 0x00000001406016E0
// iblis: differs the same object, seen through the types this unit names

struct Map;
unsigned char sub_0000000140CCB6D0(const Map* m);   // 0x0000000140CCB6D0
// iblis: differs read here as the state byte it returns, compared with 7
extern Map* g_0000000141E076B0;   // 0x0000000141E076B0
// iblis: differs the same object, seen through the types this unit names

inline Widget* CastWidget_140CCB130(Widget* widget)
{
    if (widget) {
        WidgetType* expected = sub_0000000140600220();
        for (WidgetType* type = widget->type(); type; type = type->parent) {
            if (type == expected)
                return widget;
        }
    }
    return nullptr;
}

struct Toggle_140CCB130
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void SetChecked(bool bChecked);   // slot 9
    virtual void SetEnabled(bool bEnabled);   // slot 10
};

struct Options_140CCB130 : Widget
{
    char unk0x008[0x210];
    Toggle_140CCB130* pToggle;              // 0x218
    char unk0x220[0x40];
    bool bExpansion;                        // 0x260

    void sub_0000000140CCB130(bool bExpansion);
};

// Shows the game-version toggle's state and sets the legend's text to match.
// Inferred: the parameter goes to its uses through a small class with a constructor. That leaves its argument slot free, and the
// image saves a register there.
template<class T>
struct ParamHold
{
    T v;

    ParamHold(T p) : v(p) {}
};

// 0x0000000140CCB130
void Options_140CCB130::sub_0000000140CCB130(bool bOn)
{
    ParamHold<bool> t_bOn(bOn);
    bExpansion = t_bOn.v;
    pToggle->SetChecked(t_bOn.v);
    pToggle->SetEnabled(t_bOn.v);
    Widget* pLegend = CastWidget_140CCB130(Panel::UI_FindDescendantByName(this, "CharacterOptionsLegend"));
    if (!pLegend)
        return;
    StringView_1401A9400 tName;
    if (!bExpansion)
    {
        if (sub_0000000140CCB6D0(g_0000000141E076B0) == 7)
        {
            sub_00000001406016E0(pLegend, 2);
            return;
        }
        tName = { "LegacyGameVersionSwitch", 0x17 };
    }
    else
        tName = { "RotWLong", 8 };
    const char* pszText = (const char*)sub_0000000140477D70(&tName);
    String_1400357E0 tText;
    sub_000000014005CDB0(&tText, pszText, Length_140CCB130(pszText));
    sub_00000001406013D0(pLegend, 2, tText);
}
