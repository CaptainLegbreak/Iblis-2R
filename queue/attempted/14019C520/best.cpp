// iblis: std:c++17
struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* pParent;                    // 0x10
};
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9(int nUnused);        // +0x48
    virtual void Slot10(int nUnused);       // +0x50
    virtual WidgetType* GetType();          // +0x58
    const char* szName;                     // 0x08
    char unk0x10[0x48];
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60
    char unk0x68[0x108];
};
Widget* sub_0000000140667550(Widget* pObject, const char* szName);   // 0x0000000140667550
// iblis: differs the same function, seen through the types this unit names
WidgetType* sub_0000000140668440();   // 0x0000000140668440
// iblis: differs the same function, seen through the types this unit names
// A widget as the class asked for, or null when it isn't one.
__forceinline Widget* Cast(Widget* pWidget, WidgetType* (*pfnType)())
{
    if (pWidget)
    {
        WidgetType* const pWanted = pfnType();
        for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->pParent)
        {
            if (pType == pWanted)
                return pWidget;
        }
    }
            for (int nNone = 0; nNone < 0; ++nNone) {}
    return nullptr;
}
#include <cstring>
#include <new>
static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
template<class T> struct ArgClass_E { T n; __forceinline ArgClass_E(const ArgClass_E& o) : n(o.n) {} };
template<class T> __forceinline T ArgCopy_E(const T& r) { return ArgClass_E<T>((const ArgClass_E<T>&)r).n; }
template<class T> __forceinline T ArgValue_E(T v) { return v; }
template<class T> struct Par_E { T n; __forceinline Par_E(T x) : n(x) {} };
template<class T> __forceinline T SampleA_E(const T& r) { const T n = r; _ReadWriteBarrier(); return n; }
template<class T> __forceinline T SampleB_E(const T& r) { _ReadWriteBarrier(); return r; }
struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned int nAlignment);
};
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
extern const void* const g_000000014173E278[];   // 0x000000014173E278
extern int g_0000000141D705D8;   // 0x0000000141D705D8
int sub_000000014019EB10(char* szBuffer, const char* szFormat, ...);   // 0x000000014019EB10
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct NameString
{
    char aData[0x28];                       // 0x00

    __forceinline NameString(const char* szText) { sub_000000014005CDA0((String_140035890*)this, szText, *szText ? strlen(szText) : 0); }
};
// A plain widget, made by code and not from a layout.
struct NewWidget
{
    const void* pVtbl;                      // 0x00
    NameString tName;                       // 0x08
    Widget* pParent;                        // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    void* p48;                              // 0x48
    bool b50;                               // 0x50
    bool b51;                               // 0x51
    bool bFitToParent;                      // 0x52
    void* p58;                              // 0x58
    void* p60;                              // 0x60
    void* p68;                              // 0x68
    long long nPosition;                    // 0x70
    long long nSize;                        // 0x78
    float fScale;                           // 0x80

    __forceinline NewWidget(Widget* pOwner, const char* szName) : pVtbl(g_000000014173E278), tName(szName), pParent(pOwner), p38(nullptr), p40(nullptr), p48(nullptr), b50(true), b51(true), bFitToParent(false), p58(nullptr), p60(nullptr), p68(nullptr), nPosition(0), nSize(0), fScale(1.0f) {}
};
struct Context_140667470;
struct Node_140667470;
void sub_0000000140667050(Context_140667470* pContext, Node_140667470* pClone);   // 0x0000000140667050
struct TabBar : Widget
{
    char unk0x170[0x3E8];
    int nTabs;                              // 0x558
};
struct WaypointsPanel : Widget
{
    Widget* m_tabBar;                       // 0x170

    void OnLoaded();
};
void sub_000000014019D890(WaypointsPanel* pPanel);   // 0x000000014019D890
__forceinline int CompareNames(const char* szLeft, const char* szRight)
{
    struct W_nLeft_1 { unsigned int v; }; W_nLeft_1 w_nLeft; w_nLeft.v = (unsigned char)*szLeft++; unsigned int nLeft = w_nLeft.v;
    struct W_nRight_2 { unsigned int v; }; W_nRight_2 w_nRight; w_nRight.v = (unsigned char)*szRight++; unsigned int nRight = w_nRight.v;
    while (nLeft && nLeft == nRight)
    {
        nLeft = (unsigned char)*szLeft++;
        nRight = (unsigned char)*szRight++;
    }
    return (int)nLeft - (int)nRight;
}
__forceinline Widget* FindChild(Widget* pWidget, const char* szName)
{
    { Widget** pp = pWidget->ppChildren, **ppEnd = pp + pWidget->nChildren; while ( pp != ppEnd)
    {

        if (CompareNames((*pp)->szName, szName) == 0)
            return (*pp);
         ++pp;
    } }
    return nullptr;
}

// Adds a widget for every tab of the bar, and hides the templates the rows are made from.
// 0x000000014019C520
void WaypointsPanel::OnLoaded()
{
    g_0000000141D705D8 = -1;
    m_tabBar = Cast(sub_0000000140667550(this, "Tabs"), sub_0000000140668440);
    if (m_tabBar)
    {
        for (int i = 0; i < static_cast<TabBar*>(m_tabBar)->nTabs; ++i)
        {
            char szName[24];
            sub_000000014019EB10(ArgValue_E(szName), "Tab%d", i);
            IAllocator_00000001415B6610* const pAllocator = &g_0000000141A87F18;
            void* const pMemory = pAllocator->Allocate(sizeof(NewWidget), 4);
            struct W_o_pTab_4 { NewWidget* v; }; W_o_pTab_4 w_o_pTab; w_o_pTab.v = pMemory ? ::new (pMemory) NewWidget(this, szName) : nullptr; NewWidget*& o_pTab = w_o_pTab.v;
            NewWidget*& pTab = o_pTab;
            sub_0000000140667050((Context_140667470*)this, (Node_140667470*)pTab);
        }
    }
    if (Widget* const templates = FindChild(this, "Templates"))
    {
        templates->Slot9(0);
        templates->Slot10(0);
        sub_000000014019D890(this);
    }
}
