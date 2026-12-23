// Sets the panel up: finds its tooltip widget and its legend, then outside sprite mode finds the two pentagrams and
// binds the "Previous Menu" entry; the tooltip widget is shown when that applies.
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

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
Widget* UI_FindDescendantByName(Widget*, const char*);   // 0x0000000140667600
WidgetType* sub_000000014066FAD0();   // 0x000000014066FAD0
// iblis: differs This caller compares the returned type pointer with each widget ancestor.

Widget* sub_0000000140D12570(Widget* pRoot);   // 0x0000000140D12570

struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* sub_0000000140667550(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
void sub_0000000140D11F40(void* pPanel);   // 0x0000000140D11F40
struct Panel_140CFE5D0;
struct Setting_00000001400A4060;
void sub_0000000140D10360(Panel_140CFE5D0* pPanel, unsigned long long nKey, Setting_00000001400A4060* pSource, String_140088E90* pName);   // 0x0000000140D10360

struct Tooltip_140D0FBB0
{
    char unk0x00[0xD0];
    bool bVisible;                          // 0xD0
};
struct List_1406BB620
{
    void Link();   // 0x00000001406BB620
};

struct UI
{
    char unk0x00[0xB9];
    bool bEnabled;                          // 0xB9
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern float g_0000000141EDE590;   // 0x0000000141EDE590
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

struct Panel_140D0FBB0
{
    char unk0x000[0x168];
    void* pLeftPentagram;                   // 0x168
    void* pRightPentagram;                  // 0x170
    Widget* pLegend;                        // 0x178
    Tooltip_140D0FBB0* pTooltip;            // 0x180
};

inline bool SpriteMode_140D0FBB0(const UI* pUI)
{
    if (pUI)
        return pUI->bEnabled;
    return g_0000000141EDE590 > 0.0f;
}

inline bool IsKind_140D0FBB0(WidgetType* pType, WidgetType* pWanted)
{
    for (; pType; pType = pType->parent)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

inline Widget* Cast_140D0FBB0(Widget* pWidget)
{
    return pWidget && IsKind_140D0FBB0(pWidget->type(), sub_000000014066FAD0()) ? pWidget : nullptr;
}

// 0x0000000140D0FBB0
void sub_0000000140D0FBB0(void* pPanel)
{
    Panel_140D0FBB0* pThis = static_cast<Panel_140D0FBB0*>(pPanel);
    pThis->pTooltip = reinterpret_cast<Tooltip_140D0FBB0*>(sub_0000000140D12570(static_cast<Widget*>(pPanel)));
    Widget* const pLegend = Cast_140D0FBB0(UI_FindDescendantByName(static_cast<Widget*>(pPanel), "Legend"));
    UI* const pUI = g_0000000141EF6910;
    pThis->pLegend = pLegend;
    bool bShow;
    if (SpriteMode_140D0FBB0(pUI))
    {
        bShow = g_0000000141EBE4B7 != 0;
    }
    else
    {
        pThis->pLeftPentagram = sub_0000000140667550(static_cast<Object_0000000140667550*>(pPanel), "LeftPentagram");
        pThis->pRightPentagram = sub_0000000140667550(static_cast<Object_0000000140667550*>(pPanel), "RightPentagram");
        sub_0000000140D11F40(pPanel);
        bShow = true;
        String_140088E90 tName;
        sub_000000014005CDA0((String_140035890*)&tName, "Previous Menu", 13);
        sub_0000000140D10360(static_cast<Panel_140CFE5D0*>(pPanel), 0, nullptr, &tName);
        if (!tName.bLocal)
        {
            char* pData = tName.pData;
            sub_0000000140BB4BD0()->Free(pData);
        }
    }
    Tooltip_140D0FBB0* pTooltip = pThis->pTooltip;
    if (pTooltip && bShow)
    {
        pTooltip->bVisible = true;
        reinterpret_cast<List_1406BB620*>(pTooltip)->Link();
    }
}
