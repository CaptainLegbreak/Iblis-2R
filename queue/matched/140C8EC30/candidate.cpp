// A widget of the options panel gets a new value: sets the option's row to it, unless it shows that already, and tells
// those who follow the option.
struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void OnActivate();              // slot 6
    virtual void OnDeactivate();            // slot 7
    virtual void Slot8();
    virtual void SetVisible(bool bValue);   // +0x48
    virtual void SetEnabled(bool bValue);   // +0x50
    virtual WidgetType* GetType();          // +0x58

    char pad8[0x50 - 8];
    bool active;                            // 0x50
    bool visible;                           // 0x51
    char pad52[6];
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
struct EnumType_0000000140122310;
struct Setting_140C8EC30;
// What a setting's row calls: held in place or, with its lowest bit set, elsewhere.
struct Call_140C8EC30
{
    struct Target
    {
        virtual void Slot0();
        virtual int Run(const void* pArgument);
    };
    unsigned long long nTarget;             // 0x00
    char pad08[0x20];

    Target* Get()
    {
        unsigned long long* pStorage = &nTarget;
        if (*reinterpret_cast<unsigned char*>(pStorage) & 1)
            pStorage = reinterpret_cast<unsigned long long*>(*pStorage & ~1ull);
        return reinterpret_cast<Target*>(pStorage);
    }
};
struct Setting_140C8EC30
{
    virtual void Slot0();
    virtual void Load();
    bool bText;                             // 0x08
    int nValue;                             // 0x0C
    char szText[1];                         // 0x10
};
struct Row_140C8EC30
{
    char pad00[0x10];
    Setting_140C8EC30* pSetting;                    // 0x10
    const char* szWidget;                   // 0x18
    char pad20[0x20];
    Call_140C8EC30 tShow;                           // 0x40
    Call_140C8EC30 tChange;                         // 0x68
    bool b90;                               // 0x90
};
struct Object_1407B30C0;
void sub_00000001407B30C0(Object_1407B30C0* pThis);   // 0x00000001407B30C0
struct sub_00000001407B2D20_Pipe;
int sub_00000001407B2D20(sub_00000001407B2D20_Pipe* pPipe);   // 0x00000001407B2D20
// iblis: differs it hands on the value its second step gives, which this caller uses
inline int GetValue_140C8EC30(Setting_140C8EC30* pSetting)
{
    return sub_00000001407B2D20(reinterpret_cast<sub_00000001407B2D20_Pipe*>(pSetting));
}
WidgetType* sub_0000000140619B60();   // 0x0000000140619B60
EnumType_0000000140122310* sub_0000000140646280();   // 0x0000000140646280
WidgetType* sub_00000001406559B0();   // 0x00000001406559B0
EnumType_0000000140122310* sub_000000014061B110();   // 0x000000014061B110
WidgetType* sub_000000014060BB50();   // 0x000000014060BB50
EnumType_0000000140122310* sub_00000001406034D0();   // 0x00000001406034D0
struct Carousel_140C8EC30 : Widget
{
    char pad68[0x7EC - 0x68];
    int nSelected;                          // 0x7EC

    void Select(int nOption);   // 0x000000014061ABF0
};
struct ScrollController_140646BB0;
void sub_0000000140646BB0(ScrollController_140646BB0* pThis, int nValue, bool bManual, bool bNotify);   // 0x0000000140646BB0
struct Slider_140C8EC30 : Widget
{
    char pad68[0x5B8 - 0x68];
    int nMaximum;                           // 0x5B8
    char pad5BC[0x5C4 - 0x5BC];
    int nValue;                             // 0x5C4

    void SetValue(int n, bool bManual, bool bNotify) { sub_0000000140646BB0(reinterpret_cast<ScrollController_140646BB0*>(this), n, bManual, bNotify); }
};
struct Screen_1406562A0;
void sub_0000000140656890(Screen_1406562A0* pScreen, int nMode);   // 0x0000000140656890
struct DropDown_140C8EC30 : Widget
{
    char pad68[0x3598 - 0x68];
    int nMode;                              // 0x3598
};
struct Keys_140C8EC30 : Widget
{
    char pad68[0x558 - 0x68];
    void* pTextBegin;                       // 0x558
    void* pTextEnd;                         // 0x560
    char pad568[0x580 - 0x568];
    void* p580;                             // 0x580
    char pad588[0x12E4 - 0x588];
    int nChoice;                            // 0x12E4
    bool bChosen;                           // 0x12E8

    int GetChoice() const { return bChosen ? nChoice : -1; }
};
void sub_000000014061BE10(Keys_140C8EC30* pKeys, int nChoice);   // 0x000000014061BE10
// iblis: differs the key list is a widget here
struct CheckBox_140C8EC30 : Widget
{
    char pad68[0xA88 - 0x68];
    unsigned char bOn;                      // 0xA88
};
struct Object;
void sub_000000014060C1B0(Object* pObject, unsigned char nMode);   // 0x000000014060C1B0
struct Panel_140C8EC30 : Widget
{
    char pad68[0x198 - 0x68];
    bool bChanged;                          // 0x1A0
    bool bApply;                            // 0x1A1
};

// Whether a widget's type is, or derives from, the wanted one.
inline Widget* As_140C8EC30(Widget* pWidget, WidgetType* pWanted)
{
    for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
    {
        if (pType == pWanted)
            return pWidget;
    }
    return nullptr;
}

template <typename T, typename Type>
inline T* Cast_140C8EC30(Widget* pWidget, Type* (*pfnType)())
{
    return static_cast<T*>(As_140C8EC30(pWidget, reinterpret_cast<WidgetType*>(pfnType())));
}

__forceinline bool SetValue_140C8EC30(Widget* pWidget, int nValue)
{
    if (Carousel_140C8EC30* pCarousel = Cast_140C8EC30<Carousel_140C8EC30>(pWidget, sub_0000000140619B60))
    {
        if (pCarousel->nSelected == nValue)
            return false;
        pCarousel->Select(nValue);
        return true;
    }
    if (Slider_140C8EC30* pSlider = Cast_140C8EC30<Slider_140C8EC30>(pWidget, sub_0000000140646280))
    {
        if (pSlider->nValue == nValue)
            return false;
        pSlider->SetValue(nValue, true, true);
        return true;
    }
    if (DropDown_140C8EC30* pDropDown = Cast_140C8EC30<DropDown_140C8EC30>(pWidget, sub_00000001406559B0))
    {
        if (pDropDown->nMode == nValue)
            return false;
        sub_0000000140656890(reinterpret_cast<Screen_1406562A0*>(pDropDown), nValue);
        return true;
    }
    if (Keys_140C8EC30* pKeys = Cast_140C8EC30<Keys_140C8EC30>(pWidget, sub_000000014061B110))
    {
        if (pKeys->GetChoice() == nValue)
            return false;
        sub_000000014061BE10(pKeys, nValue);
        return true;
    }
    if (CheckBox_140C8EC30* pBox = Cast_140C8EC30<CheckBox_140C8EC30>(pWidget, sub_000000014060BB50))
    {
        if (pBox->bOn == nValue)
            return false;
        sub_000000014060C1B0(reinterpret_cast<Object*>(pBox), nValue != 0);
        return true;
    }
    if (Cast_140C8EC30<Widget>(pWidget, sub_00000001406034D0))
        return false;
    return false;
}

// 0x0000000140C8EC30
void sub_0000000140C8EC30(Row_140C8EC30* pRow, Panel_140C8EC30* pPanel, int nValue)
{
    Widget* pWidget = UI_FindDescendantByName(pPanel, pRow->szWidget);
    if (!pWidget || !pRow->pSetting)
        return;
    if (!SetValue_140C8EC30(pWidget, nValue))
        return;
    if (pPanel->bApply || pRow->b90)
        sub_00000001407B30C0(reinterpret_cast<Object_1407B30C0*>(pRow->pSetting));
    pRow->tShow.Get()->Run(pPanel);
    pRow->tChange.Get()->Run(pPanel);
    pPanel->bChanged = true;
}
