struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};
struct Widget
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08();
    virtual void SetActive(bool bActive);    // 0x48
    virtual void SetVisible(bool bVisible);  // 0x50
    virtual WidgetType* GetType();           // 0x58
};
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* sub_0000000140667550(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
inline Widget* FindChild(Widget* pRoot, const char* szName)
{
    return (Widget*)sub_0000000140667550((Object_0000000140667550*)pRoot, szName);
}
WidgetType* sub_0000000140681A50();   // 0x0000000140681A50
WidgetType* sub_000000014067B4F0();   // 0x000000014067B4F0
struct Panel_140D48C80;
unsigned char sub_0000000140D48C80(Panel_140D48C80* pPanel);   // 0x0000000140D48C80
extern int g_0000000141D706B0;   // 0x0000000141D706B0
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    String_140035890& operator=(const String_140035890& tOther)
    {
        if (this != &tOther)
            assign(tOther.pData, tOther.nSize);
        return *this;
    }
};
struct TextBox_140D48320 : Widget
{
    char unk0x008[0x558 - 0x8];
    String_140035890 tText;                 // 0x558
};
struct Toggle_140D48320 : Widget
{
    char unk0x008[0xA88 - 0x8];
    bool bOn;                               // 0xA88
};
struct Panel_140D48320 : Widget
{
    char unk0x008[0x19A - 0x8];
    bool bLadder;                           // 0x19A
    bool bHardcore;                         // 0x19B
    char nVersion;                          // 0x19C
    char unk0x19D[0x1A0 - 0x19D];
    String_140035890 tName;                 // 0x1A0
};

// Returns the widget only when its type is, or derives from, the wanted one.
__forceinline TextBox_140D48320* AsTextBox_140D48320(Widget* pWidget)
{
    if (pWidget)
    {
        WidgetType* pWanted = sub_0000000140681A50();
        for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return (TextBox_140D48320*)pWidget;
        }
    }
    return nullptr;
}
// Returns the widget only when its type is, or derives from, the wanted one.
__forceinline Toggle_140D48320* AsToggle_140D48320(Widget* pWidget)
{
    if (pWidget)
    {
        WidgetType* pWanted = sub_000000014067B4F0();
        for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return (Toggle_140D48320*)pWidget;
        }
    }
    return nullptr;
}

// Takes over what the panel's input container holds: the typed name, the ladder and hardcore choices, and the game
// version, from the expansion toggle or else from the dropdown.
// 0x0000000140D48320
void sub_0000000140D48320(Panel_140D48320* pPanel)
{
    Widget* pInput = FindChild(pPanel, "InputContainer");
    TextBox_140D48320* pText = AsTextBox_140D48320(FindChild(pInput, "InputText"));
    pPanel->tName = pText->tText;
    Toggle_140D48320* pLadder = AsToggle_140D48320(FindChild(pInput, "LadderToggle"));
    if (pLadder)
        pPanel->bLadder = pLadder->bOn && g_0000000141D706B0 == 1;
    Toggle_140D48320* pHardcore = AsToggle_140D48320(FindChild(pInput, "HardcoreCheckbox"));
    if (pHardcore)
        pPanel->bHardcore = pHardcore->bOn;
    Toggle_140D48320* pExpansion = AsToggle_140D48320(FindChild(pInput, "ExpansionCheckbox"));
    if (pExpansion)
        pPanel->nVersion = pExpansion->bOn ? 2 : 1;
    else
        pPanel->nVersion = sub_0000000140D48C80((Panel_140D48C80*)pPanel);
}
