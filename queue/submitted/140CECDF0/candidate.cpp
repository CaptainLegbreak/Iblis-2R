extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)

struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
};

struct Rect_140673810
{
    int nA;                                 // 0x00
    int nB;                                 // 0x04
    int nC;                                 // 0x08
    int nD;                                 // 0x0C
};
Widget* sub_00000001401E3850();   // 0x00000001401E3850
void sub_0000000140679B60(Widget* pTooltip, const char* szName, Rect_140673810 tRect, void* pText, const char* szExtra);   // 0x0000000140679B60
struct Style_1406732B0
{
    char aData[0x258];
};
extern Style_1406732B0 g_0000000141A883D0;   // 0x0000000141A883D0

struct Child_140CECDF0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void ShowTooltip();
    unsigned char pad08[0x51 - 0x08];
    bool bVisible;                          // 0x51
    unsigned char pad52[0x58 - 0x52];
    Child_140CECDF0** ppChildren;           // 0x58
    unsigned long long nChildren;           // 0x60

    __forceinline void VisitChildren()
    {
        if (!bVisible)
            return;
        Child_140CECDF0** ppEnd = ppChildren + nChildren;
        for (Child_140CECDF0** pp = ppChildren; pp != ppEnd; ++pp)
        {
            if ((*pp)->bVisible)
                (*pp)->ShowTooltip();
        }
    }
};

struct Tooltip_140CECDF0 : Child_140CECDF0
{
    unsigned char pad68[0x288 - 0x68];
    const char* szTooltip;                  // 0x288
    unsigned char pad290[0x2B0 - 0x290];
    Rect_140673810 tTooltipRect;            // 0x2B0

    void ShowTooltip() override;
};

// Shows the widget's own tooltip text, when it has one, then passes the call on to its visible children.
// 0x0000000140CECDF0
void Tooltip_140CECDF0::ShowTooltip()
{
    const char* sz = szTooltip;
    Rect_140673810 tRect = tTooltipRect;
    if (strlen(sz))
    {
        if (Widget* pTooltip = sub_00000001401E3850())
            sub_0000000140679B60(pTooltip, sz, tRect, &g_0000000141A883D0, "");
    }
    VisitChildren();
}
