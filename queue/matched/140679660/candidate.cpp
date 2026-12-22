struct Size_1405E9A20
{
    int nWidth;
    int nHeight;
};
Size_1405E9A20 sub_0000000140655D10();   // 0x0000000140655D10
float sub_0000000140655E30();   // 0x0000000140655E30

struct EnumType_000000014014D5A0
{
    char aUnknown000[0x10];
    EnumType_000000014014D5A0* pBase;       // 0x10
};
EnumType_000000014014D5A0* sub_000000014066E1E0();   // 0x000000014066E1E0

struct Widget
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10();
    virtual EnumType_000000014014D5A0* GetType();   // 0x58
};
struct UI;
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
extern UI* g_0000000141EF6910; // 0x0000000141EF6910

struct Timer_14067A890;
void sub_000000014067A890(Timer_14067A890* pTimer);   // 0x000000014067A890

struct Counter_140679660
{
    char aUnknown000[0xA40];
    int nMargin;                            // 0xA40
};
void sub_00000001406793F0(Counter_140679660* pCounter);   // 0x00000001406793F0

inline bool IsPanel_140679660(Widget* pWidget)
{
    if (!pWidget)
        return false;
    EnumType_000000014014D5A0* pPanel = sub_000000014066E1E0();
    for (EnumType_000000014014D5A0* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pPanel)
            return true;
    }
    return false;
}

// Sets the counter up, starts its clock, and widens its margin by the part of the screen the panel borders leave free.
// 0x0000000140679660
void sub_0000000140679660(Counter_140679660* pCounter)
{
    sub_00000001406793F0(pCounter);
    sub_000000014067A890((Timer_14067A890*)pCounter);
    if (!g_0000000141EF6910)
        return;
    if (IsPanel_140679660(sub_000000014068FC60(g_0000000141EF6910, "PanelBordersPanel")))
    {
        Size_1405E9A20 tScreen = sub_0000000140655D10();
        const float fScale = sub_0000000140655E30();
        const int nWidth = tScreen.nWidth - (int)(tScreen.nWidth * fScale);
        const int nHeight = tScreen.nHeight - (int)(tScreen.nHeight * fScale);
        if (nWidth > nHeight)
            pCounter->nMargin += nWidth;
        else
            pCounter->nMargin += nHeight;
    }
}
