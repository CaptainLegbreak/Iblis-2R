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
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
struct EnumType_000000014014D5A0;
struct Setting_140D11670;
// What a setting's row calls: held in place or, with its lowest bit set, elsewhere.
struct Call_140D11670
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
struct Setting_140D11670
{
    virtual void Slot0();
    virtual void Load();
    bool bText;                             // 0x08
    int nValue;                             // 0x0C
    char szText[1];                         // 0x10
};
struct Row_140D11670
{
    char pad00[0x10];
    Setting_140D11670* pSetting;                    // 0x10
    const char* szWidget;                   // 0x18
    char pad20[0x20];
    Call_140D11670 tShow;                           // 0x40
    Call_140D11670 tChange;                         // 0x68
    bool b90;                               // 0x90
};
struct Object_1408241E0;
void sub_00000001408241E0(Object_1408241E0* pThis);   // 0x00000001408241E0
struct sub_0000000140823E40_Pipe;
int sub_0000000140823E40(sub_0000000140823E40_Pipe* pPipe);   // 0x0000000140823E40
// iblis: differs it hands on the value its second step gives, which this caller uses
inline int GetValue_140D11670(Setting_140D11670* pSetting)
{
    return sub_0000000140823E40(reinterpret_cast<sub_0000000140823E40_Pipe*>(pSetting));
}
WidgetType* sub_0000000140689550();   // 0x0000000140689550
EnumType_000000014014D5A0* sub_00000001406B5A30();   // 0x00000001406B5A30
WidgetType* sub_00000001406C5290();   // 0x00000001406C5290
EnumType_000000014014D5A0* sub_000000014068AB00();   // 0x000000014068AB00
WidgetType* sub_000000014067B4F0();   // 0x000000014067B4F0
EnumType_000000014014D5A0* sub_0000000140672D80();   // 0x0000000140672D80
struct Carousel_140D11670 : Widget
{
    char pad68[0x7EC - 0x68];
    int nSelected;                          // 0x7EC

    void Select(int nOption);   // 0x000000014068A5E0
};
struct ScrollController_1406B6360;
void sub_00000001406B6360(ScrollController_1406B6360* pThis, int nValue, bool bManual, bool bNotify);   // 0x00000001406B6360
struct Slider_140D11670 : Widget
{
    char pad68[0x5B8 - 0x68];
    int nMaximum;                           // 0x5B8
    char pad5BC[0x5C4 - 0x5BC];
    int nValue;                             // 0x5C4

    void SetValue(int n, bool bManual, bool bNotify) { sub_00000001406B6360(reinterpret_cast<ScrollController_1406B6360*>(this), n, bManual, bNotify); }
};
struct Screen_1406C5B80;
void sub_00000001406C6170(Screen_1406C5B80* pScreen, int nMode);   // 0x00000001406C6170
struct DropDown_140D11670 : Widget
{
    char pad68[0x3598 - 0x68];
    int nMode;                              // 0x3598
};
struct Keys_140D11670 : Widget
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
void sub_000000014068B800(Keys_140D11670* pKeys, int nChoice);   // 0x000000014068B800
// iblis: differs the key list is a widget here
struct CheckBox_140D11670 : Widget
{
    char pad68[0xA88 - 0x68];
    unsigned char bOn;                      // 0xA88
};
struct Object;
void sub_000000014067BB50(Object* pObject, unsigned char nMode);   // 0x000000014067BB50
struct Panel_140D11670 : Widget
{
    char pad68[0x1A0 - 0x68];
    bool bChanged;                          // 0x1A0
    bool bApply;                            // 0x1A1
};

// Whether a widget's type is, or derives from, the wanted one.
inline Widget* As_140D11670(Widget* pWidget, WidgetType* pWanted)
{
    for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
    {
        if (pType == pWanted)
            return pWidget;
    }
    return nullptr;
}

template <typename T, typename Type>
inline T* Cast_140D11670(Widget* pWidget, Type* (*pfnType)())
{
    return static_cast<T*>(As_140D11670(pWidget, reinterpret_cast<WidgetType*>(pfnType())));
}

__forceinline bool SetValue_140D11670(Widget* pWidget, int nValue)
{
    if (Carousel_140D11670* pCarousel = Cast_140D11670<Carousel_140D11670>(pWidget, sub_0000000140689550))
    {
        if (pCarousel->nSelected == nValue)
            return false;
        pCarousel->Select(nValue);
        return true;
    }
    if (Slider_140D11670* pSlider = Cast_140D11670<Slider_140D11670>(pWidget, sub_00000001406B5A30))
    {
        if (pSlider->nValue == nValue)
            return false;
        pSlider->SetValue(nValue, true, true);
        return true;
    }
    if (DropDown_140D11670* pDropDown = Cast_140D11670<DropDown_140D11670>(pWidget, sub_00000001406C5290))
    {
        if (pDropDown->nMode == nValue)
            return false;
        sub_00000001406C6170(reinterpret_cast<Screen_1406C5B80*>(pDropDown), nValue);
        return true;
    }
    if (Keys_140D11670* pKeys = Cast_140D11670<Keys_140D11670>(pWidget, sub_000000014068AB00))
    {
        if (pKeys->GetChoice() == nValue)
            return false;
        sub_000000014068B800(pKeys, nValue);
        return true;
    }
    if (CheckBox_140D11670* pBox = Cast_140D11670<CheckBox_140D11670>(pWidget, sub_000000014067B4F0))
    {
        if (pBox->bOn == nValue)
            return false;
        sub_000000014067BB50(reinterpret_cast<Object*>(pBox), nValue != 0);
        return true;
    }
    if (Cast_140D11670<Widget>(pWidget, sub_0000000140672D80))
        return false;
    return false;
}

// 0x0000000140D11670
void sub_0000000140D11670(Row_140D11670* pRow, Panel_140D11670* pPanel, int nValue)
{
    Widget* pWidget = UI_FindDescendantByName(pPanel, pRow->szWidget);
    if (!pWidget || !pRow->pSetting)
        return;
    if (!SetValue_140D11670(pWidget, nValue))
        return;
    if (pPanel->bApply || pRow->b90)
        sub_00000001408241E0(reinterpret_cast<Object_1408241E0*>(pRow->pSetting));
    pRow->tShow.Get()->Run(pPanel);
    pRow->tChange.Get()->Run(pPanel);
    pPanel->bChanged = true;
}
