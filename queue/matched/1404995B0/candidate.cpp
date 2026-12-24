struct EnumType_0000000140122310
{
    char aUnknown00[0x10];
    EnumType_0000000140122310* pBase;       // 0x10
};
struct Widget
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10();
    virtual EnumType_0000000140122310* GetType();   // 0x58
};
Widget* UI_FindDescendantByName(Widget*, const char*);   // 0x00000001405F7CC0
EnumType_0000000140122310* sub_00000001405F8B00();   // 0x00000001405F8B00
// iblis: differs the tree declares it void(), but here its result (the type of a tab bar) is compared with the widget's
EnumType_0000000140122310* sub_000000014060F1E0();   // 0x000000014060F1E0
void sub_00000001405FADC0(Widget* pWidget, int nTab, int nFlags);   // 0x00000001405FADC0
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
bool sub_0000000140BA7B60(void* pThis, int nArg);   // 0x0000000140BA7B60
// iblis: differs the caller passes a second argument (1) that the tree's one-argument prototype leaves out

struct Player_1404995B0
{
    unsigned char nFlags;                   // 0x00
    char aUnknown01[0xA8 - 0x01];
};
extern char g_0000000141D3AA00[672];   // 0x0000000141D3AA00
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern bool g_0000000141C78737;   // 0x0000000141C78737

struct Panel_1404995B0
{
    char aUnknown000[0x170];
    Widget* pTabs;                          // 0x170
    Widget* pCharacters;                    // 0x178
};

inline bool IsA_1404995B0(Widget* pWidget, EnumType_0000000140122310* pWanted)
{
    for (EnumType_0000000140122310* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}
template <EnumType_0000000140122310* (*GetWanted)()>
inline Widget* Cast_1404995B0(Widget* pWidget)
{
    if (pWidget && IsA_1404995B0(pWidget, GetWanted()))
        return pWidget;
    return nullptr;
}

// Finds the panel's tabs and character list; opens the second tab unless the service is up and the player has flag 0x10.
// 0x00000001404995B0
void sub_00000001404995B0(Panel_1404995B0* pPanel)
{
    g_0000000141C78737 = false;
    pPanel->pTabs = Cast_1404995B0<sub_00000001405F8B00>(UI_FindDescendantByName((Widget*)pPanel, "Tabs"));
    pPanel->pCharacters = Cast_1404995B0<sub_000000014060F1E0>(UI_FindDescendantByName((Widget*)pPanel, "CharacterList"));
    if (sub_0000000140BA7B60((char*)sub_0000000140B8B7B0() + 0x544FC0, 1)
        && (((Player_1404995B0*)g_0000000141D3AA00)[(unsigned int)g_PlayerIndex].nFlags & 0x10))
        return;
    sub_00000001405FADC0(pPanel->pTabs, 1, 0);
}
