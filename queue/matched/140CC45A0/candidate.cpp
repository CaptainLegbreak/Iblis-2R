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
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* sub_00000001405F7C10(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
inline Widget* FindChild(Widget* pRoot, const char* szName)
{
    return (Widget*)sub_00000001405F7C10((Object_00000001405F7C10*)pRoot, szName);
}
WidgetType* sub_00000001406120A0();   // 0x00000001406120A0
WidgetType* sub_000000014060BB50();   // 0x000000014060BB50
struct Panel_140CC4F00;
unsigned char sub_0000000140CC4F00(Panel_140CC4F00* pPanel);   // 0x0000000140CC4F00
extern int g_0000000141C814A4;   // 0x0000000141C814A4
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    String_1400357E0& operator=(const String_1400357E0& tOther)
    {
        if (this != &tOther)
            assign(tOther.pData, tOther.nSize);
        return *this;
    }
};
struct TextBox_140CC45A0 : Widget
{
    char unk0x008[0x558 - 0x8];
    String_1400357E0 tText;                 // 0x558
};
struct Toggle_140CC45A0 : Widget
{
    char unk0x008[0xA88 - 0x8];
    bool bOn;                               // 0xA88
};
struct Panel_140CC45A0 : Widget
{
    char unk0x008[0x19A - 0x8];
    bool bLadder;                           // 0x19A
    bool bHardcore;                         // 0x19B
    char nVersion;                          // 0x19C
    char unk0x19D[0x1A0 - 0x19D];
    String_1400357E0 tName;                 // 0x1A0
};

// Returns the widget only when its type is, or derives from, the wanted one.
__forceinline TextBox_140CC45A0* AsTextBox_140CC45A0(Widget* pWidget)
{
    if (pWidget)
    {
        WidgetType* pWanted = sub_00000001406120A0();
        for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return (TextBox_140CC45A0*)pWidget;
        }
    }
    return nullptr;
}
// Returns the widget only when its type is, or derives from, the wanted one.
__forceinline Toggle_140CC45A0* AsToggle_140CC45A0(Widget* pWidget)
{
    if (pWidget)
    {
        WidgetType* pWanted = sub_000000014060BB50();
        for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return (Toggle_140CC45A0*)pWidget;
        }
    }
    return nullptr;
}

// Takes over what the panel's input container holds: the typed name, the ladder and hardcore choices, and the game
// version, from the expansion toggle or else from the dropdown.
// 0x0000000140CC45A0
void sub_0000000140CC45A0(Panel_140CC45A0* pPanel)
{
    Widget* pInput = FindChild(pPanel, "InputContainer");
    TextBox_140CC45A0* pText = AsTextBox_140CC45A0(FindChild(pInput, "InputText"));
    pPanel->tName = pText->tText;
    Toggle_140CC45A0* pLadder = AsToggle_140CC45A0(FindChild(pInput, "LadderToggle"));
    if (pLadder)
        pPanel->bLadder = pLadder->bOn && g_0000000141C814A4 == 1;
    Toggle_140CC45A0* pHardcore = AsToggle_140CC45A0(FindChild(pInput, "HardcoreCheckbox"));
    if (pHardcore)
        pPanel->bHardcore = pHardcore->bOn;
    Toggle_140CC45A0* pExpansion = AsToggle_140CC45A0(FindChild(pInput, "ExpansionCheckbox"));
    if (pExpansion)
        pPanel->nVersion = pExpansion->bOn ? 2 : 1;
    else
        pPanel->nVersion = sub_0000000140CC4F00((Panel_140CC4F00*)pPanel);
}
