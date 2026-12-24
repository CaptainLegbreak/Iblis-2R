// Sets the panel up: finds its tooltip widget and its legend, then outside sprite mode finds the two pentagrams and
// binds the "Previous Menu" entry; the tooltip widget is shown when that applies.
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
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

struct WidgetType
{
    unsigned char reserved[16];
    WidgetType* parent;                     // 0x10
};
struct Widget
{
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
Widget* UI_FindDescendantByName(Widget*, const char*);   // 0x00000001405F7CC0
WidgetType* sub_0000000140600220();   // 0x0000000140600220
// iblis: differs This caller compares the returned type pointer with each widget ancestor.

Widget* sub_0000000140C8FB10(Widget* pRoot);   // 0x0000000140C8FB10

struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* sub_00000001405F7C10(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
void sub_0000000140C8F4F0(void* pPanel);   // 0x0000000140C8F4F0
struct Panel_140C7B7D0;
struct Setting_0000000140093760;
void sub_0000000140C8D9A0(Panel_140C7B7D0* pPanel, unsigned long long nKey, Setting_0000000140093760* pSource, String_14007A040* pName);   // 0x0000000140C8D9A0

struct Tooltip_140C8D240
{
    char unk0x00[0xD0];
    bool bVisible;                          // 0xD0
};
struct List_14064BE70
{
    void Link();   // 0x000000014064BE70
};

struct UI
{
    char unk0x00[0xB9];
    bool bEnabled;                          // 0xB9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

struct Panel_140C8D240
{
    char unk0x000[0x168];
    void* pLeftPentagram;                   // 0x168
    void* pRightPentagram;                  // 0x170
    Widget* pLegend;                        // 0x178
    Tooltip_140C8D240* pTooltip;            // 0x180
};

inline bool SpriteMode_140C8D240(const UI* pUI)
{
    if (pUI)
        return pUI->bEnabled;
    return g_0000000141DEF328 > 0.0f;
}

inline bool IsKind_140C8D240(WidgetType* pType, WidgetType* pWanted)
{
    for (; pType; pType = pType->parent)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

inline Widget* Cast_140C8D240(Widget* pWidget)
{
    return pWidget && IsKind_140C8D240(pWidget->type(), sub_0000000140600220()) ? pWidget : nullptr;
}

// 0x0000000140C8D240
void sub_0000000140C8D240(void* pPanel)
{
    Panel_140C8D240* pThis = static_cast<Panel_140C8D240*>(pPanel);
    pThis->pTooltip = reinterpret_cast<Tooltip_140C8D240*>(sub_0000000140C8FB10(static_cast<Widget*>(pPanel)));
    Widget* const pLegend = Cast_140C8D240(UI_FindDescendantByName(static_cast<Widget*>(pPanel), "Legend"));
    UI* const pUI = g_0000000141E076A8;
    pThis->pLegend = pLegend;
    bool bShow;
    if (SpriteMode_140C8D240(pUI))
    {
        bShow = g_0000000141DCF25F != 0;
    }
    else
    {
        pThis->pLeftPentagram = sub_00000001405F7C10(static_cast<Object_00000001405F7C10*>(pPanel), "LeftPentagram");
        pThis->pRightPentagram = sub_00000001405F7C10(static_cast<Object_00000001405F7C10*>(pPanel), "RightPentagram");
        sub_0000000140C8F4F0(pPanel);
        bShow = true;
        String_14007A040 tName;
        sub_000000014005CDB0((String_1400357E0*)&tName, "Previous Menu", 13);
        sub_0000000140C8D9A0(static_cast<Panel_140C7B7D0*>(pPanel), 0, nullptr, &tName);
        if (!tName.bLocal)
        {
            char* pData = tName.pData;
            sub_0000000140B3AC60()->Free(pData);
        }
    }
    Tooltip_140C8D240* pTooltip = pThis->pTooltip;
    if (pTooltip && bShow)
    {
        pTooltip->bVisible = true;
        reinterpret_cast<List_14064BE70*>(pTooltip)->Link();
    }
}
