struct EnumType_000000014014D5A0
{
    char aUnknown00[0x10];
    EnumType_000000014014D5A0* pBase;       // 0x10
};
struct Widget
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10();
    virtual EnumType_000000014014D5A0* GetType();   // 0x58
};
Widget* UI_FindDescendantByName(Widget*, const char*);   // 0x0000000140667600
EnumType_000000014014D5A0* sub_0000000140668440();   // 0x0000000140668440
// iblis: differs the tree declares it void(), but here its result (the type of a tab bar) is compared with the widget's
EnumType_000000014014D5A0* sub_000000014067EB70();   // 0x000000014067EB70
void sub_000000014066A700(Widget* pWidget, int nTab, int nFlags);   // 0x000000014066A700
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
bool sub_0000000140C22830(void* pThis, int nArg);   // 0x0000000140C22830
// iblis: differs the caller passes a second argument (1) that the tree's one-argument prototype leaves out

struct Player_1404E5CF0
{
    unsigned char nFlags;                   // 0x00
    char aUnknown01[0xA8 - 0x01];
};
extern char g_0000000141E29C80[672];   // 0x0000000141E29C80
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern bool g_0000000141D67948;   // 0x0000000141D67948

struct Panel_1404E5CF0
{
    char aUnknown000[0x170];
    Widget* pTabs;                          // 0x170
    Widget* pCharacters;                    // 0x178
};

inline bool IsA_1404E5CF0(Widget* pWidget, EnumType_000000014014D5A0* pWanted)
{
    for (EnumType_000000014014D5A0* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}
template <EnumType_000000014014D5A0* (*GetWanted)()>
inline Widget* Cast_1404E5CF0(Widget* pWidget)
{
    if (pWidget && IsA_1404E5CF0(pWidget, GetWanted()))
        return pWidget;
    return nullptr;
}

// Finds the panel's tabs and character list; opens the second tab unless the service is up and the player has flag 0x10.
// 0x00000001404E5CF0
void sub_00000001404E5CF0(Panel_1404E5CF0* pPanel)
{
    g_0000000141D67948 = false;
    pPanel->pTabs = Cast_1404E5CF0<sub_0000000140668440>(UI_FindDescendantByName((Widget*)pPanel, "Tabs"));
    pPanel->pCharacters = Cast_1404E5CF0<sub_000000014067EB70>(UI_FindDescendantByName((Widget*)pPanel, "CharacterList"));
    if (sub_0000000140C22830((char*)sub_0000000140C062C0() + 0x545490, 1)
        && (((Player_1404E5CF0*)g_0000000141E29C80)[(unsigned int)g_PlayerIndex].nFlags & 0x10))
        return;
    sub_000000014066A700(pPanel->pTabs, 1, 0);
}
