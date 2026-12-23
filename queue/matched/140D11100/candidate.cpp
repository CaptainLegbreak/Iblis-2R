// Reads an option again and shows its value in the widget of its row, whatever kind of widget that is.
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
struct Setting_140D11100;
// What a setting's row calls: held in place or, with its lowest bit set, elsewhere.
struct Call_140D11100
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
struct Setting_140D11100
{
    virtual void Slot0();
    virtual void Load();
    bool bText;                             // 0x08
    int nValue;                             // 0x0C
    char szText[1];                         // 0x10
};
struct Row_140D11100
{
    char pad00[0x10];
    Setting_140D11100* pSetting;                    // 0x10
    const char* szWidget;                   // 0x18
    char pad20[0x20];
    Call_140D11100 tShow;                           // 0x40
    Call_140D11100 tChange;                         // 0x68
    bool b90;                               // 0x90
};
struct Object_1408241E0;
void sub_00000001408241E0(Object_1408241E0* pThis);   // 0x00000001408241E0
struct sub_0000000140823E40_Pipe;
int sub_0000000140823E40(sub_0000000140823E40_Pipe* pPipe);   // 0x0000000140823E40
// iblis: differs it hands on the value its second step gives, which this caller uses
inline int GetValue_140D11100(Setting_140D11100* pSetting)
{
    return sub_0000000140823E40(reinterpret_cast<sub_0000000140823E40_Pipe*>(pSetting));
}
WidgetType* sub_0000000140689550();   // 0x0000000140689550
EnumType_000000014014D5A0* sub_00000001406B5A30();   // 0x00000001406B5A30
WidgetType* sub_00000001406C5290();   // 0x00000001406C5290
EnumType_000000014014D5A0* sub_000000014068AB00();   // 0x000000014068AB00
WidgetType* sub_000000014067B4F0();   // 0x000000014067B4F0
EnumType_000000014014D5A0* sub_0000000140672D80();   // 0x0000000140672D80
struct Carousel_140D11100 : Widget
{
    char pad68[0x7EC - 0x68];
    int nSelected;                          // 0x7EC

    void Select(int nOption);   // 0x000000014068A5E0
};
struct ScrollController_1406B6360;
void sub_00000001406B6360(ScrollController_1406B6360* pThis, int nValue, bool bManual, bool bNotify);   // 0x00000001406B6360
struct Slider_140D11100 : Widget
{
    char pad68[0x5B8 - 0x68];
    int nMaximum;                           // 0x5B8
    char pad5BC[0x5C4 - 0x5BC];
    int nValue;                             // 0x5C4

    void SetValue(int n, bool bManual, bool bNotify) { sub_00000001406B6360(reinterpret_cast<ScrollController_1406B6360*>(this), n, bManual, bNotify); }
};
struct Screen_1406C5B80;
void sub_00000001406C6170(Screen_1406C5B80* pScreen, int nMode);   // 0x00000001406C6170
struct DropDown_140D11100 : Widget
{
    char pad68[0x3598 - 0x68];
    int nMode;                              // 0x3598
};
struct Keys_140D11100 : Widget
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
void sub_000000014068B800(Keys_140D11100* pKeys, int nChoice);   // 0x000000014068B800
// iblis: differs the key list is a widget here
struct CheckBox_140D11100 : Widget
{
    char pad68[0xA88 - 0x68];
    unsigned char bOn;                      // 0xA88
};
struct Object;
void sub_000000014067BB50(Object* pObject, unsigned char nMode);   // 0x000000014067BB50
WidgetType* sub_000000014066BE80();   // 0x000000014066BE80
struct Object_1406C60D0;
struct String_140035890;
int sub_00000001406C60D0(Object_1406C60D0* p, const String_140035890* text);   // 0x00000001406C60D0
struct StringView_140D11100
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_140D11100(const char* szText);
};
struct Range_140682C20
{
    void* pBegin;
    void* pEnd;

    Range_140682C20(const Range_140682C20& tOther) : pBegin(tOther.pBegin), pEnd(tOther.pEnd) {}
};
void* sub_00000001404C50D0(Range_140682C20 tRange);   // 0x00000001404C50D0
// iblis: differs the text is handed over as a range by value here, as its other caller does
extern "C" unsigned long long __cdecl strlen(const char* szText);
#pragma intrinsic(strlen)
inline unsigned long long Length_140D11100(const char* szText)
{
    return *szText ? strlen(szText) : 0;
}
inline StringView_140D11100::StringView_140D11100(const char* szText) : pData(szText), nSize(Length_140D11100(szText))
{
}

// Whether a widget's type is, or derives from, the wanted one.
inline Widget* As_140D11100(Widget* pWidget, WidgetType* pWanted)
{
    for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
    {
        if (pType == pWanted)
            return pWidget;
    }
    return nullptr;
}

template <typename T, typename Type>
inline T* Cast_140D11100(Widget* pWidget, Type* (*pfnType)())
{
    return static_cast<T*>(As_140D11100(pWidget, reinterpret_cast<WidgetType*>(pfnType())));
}

inline int Read_140D11100(Setting_140D11100* pSetting)
{
    pSetting->Load();
    return GetValue_140D11100(pSetting);
}

// 0x0000000140D11100
void sub_0000000140D11100(Row_140D11100* pRow, Widget* pPanel)
{
    Widget* pWidget = UI_FindDescendantByName(pPanel, pRow->szWidget);
    if (!pWidget || !pRow->pSetting)
        return;
    if (Carousel_140D11100* pCarousel = Cast_140D11100<Carousel_140D11100>(pWidget, sub_0000000140689550))
        pCarousel->Select(Read_140D11100(pRow->pSetting));
    else if (Slider_140D11100* pSlider = Cast_140D11100<Slider_140D11100>(pWidget, sub_00000001406B5A30))
        sub_00000001406B6360(reinterpret_cast<ScrollController_1406B6360*>(pSlider), Read_140D11100(pRow->pSetting), true, false);
    else if (DropDown_140D11100* pDropDown = Cast_140D11100<DropDown_140D11100>(pWidget, sub_00000001406C5290))
        sub_00000001406C6170(reinterpret_cast<Screen_1406C5B80*>(pDropDown), Read_140D11100(pRow->pSetting));
    else if (Keys_140D11100* pKeys = Cast_140D11100<Keys_140D11100>(pWidget, sub_000000014068AB00))
    {
        sub_000000014068B800(pKeys, Read_140D11100(pRow->pSetting));
        pKeys->p580 = sub_00000001404C50D0(*reinterpret_cast<const Range_140682C20*>(&pKeys->pTextBegin));
    }
    else if (CheckBox_140D11100* pBox = Cast_140D11100<CheckBox_140D11100>(pWidget, sub_000000014067B4F0))
        sub_000000014067BB50(reinterpret_cast<Object*>(pBox), Read_140D11100(pRow->pSetting) != 0);
    else if (Cast_140D11100<Widget>(pWidget, sub_0000000140672D80))
    {
    }
    else if (Cast_140D11100<Widget>(pWidget, sub_000000014066BE80))
    {
    }
    pRow->tShow.Get()->Run(pPanel);
}
