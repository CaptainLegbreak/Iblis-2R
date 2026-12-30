#include <cstring>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct StringView_0000000140077380
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
const char* StrGetStringByKey(const StringView_0000000140077380& tKey);   // 0x0000000140477D70

inline unsigned long long Length(const char* szText)
{
    if (*szText)
        return strlen(szText);
    return 0;
}
__forceinline const char* Localize(StringView_0000000140077380 tKey) { return StrGetStringByKey(tKey); }

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0(const char* szText) { sub_000000014005CDB0(this, szText, Length(szText)); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
// A string made from a format and what goes into it.
struct String_0000000140B47220
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_0000000140B47220(const char* szFormat, ...);   // 0x0000000140B47220
    ~String_0000000140B47220()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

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
};
WidgetType* sub_0000000140643200();   // 0x0000000140643200

// The widget when its type is, or derives from, a row's.
inline Widget* AsRow(Widget* pWidget)
{
    if (!pWidget)
        return nullptr;
    WidgetType* const pWanted = sub_0000000140643200();
    for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
    {
        if (pType == pWanted)
            return pWidget;
    }
    return nullptr;
}

struct Panel;
struct Handler_1406013D0;
struct StringView_1406013D0;
struct Handler_1406016E0;
struct Focus_140C79C00
{
    char a000[0x188];
    Panel* pPanel;                          // 0x188
    Widget* pWidget;                        // 0x190
};
struct UI
{
    char a00[0xD0];
    Focus_140C79C00* group;                // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Panel
{
    char a000[0x440];
    Widget* widget;                             // 0x440
};
Panel* sub_0000000140156960();   // 0x0000000140156960
void sub_00000001406013D0(Handler_1406013D0* pHandler, int nIndex, const StringView_1406013D0* pText);   // 0x00000001406013D0
void sub_00000001406016E0(Handler_1406016E0* pHandler, int nIndex);   // 0x00000001406016E0

// The row of prompts along the bottom of the screen.
struct Prompts
{
    void Set(int nIndex, const String_1400357E0& tText) { sub_00000001406013D0((Handler_1406013D0*)this, nIndex, (const StringView_1406013D0*)&tText); }
    void Clear(int nIndex) { sub_00000001406016E0((Handler_1406016E0*)this, nIndex); }
};

// Shows the controller prompts of the hirelings' panel, "hire" and "show skills", while one of its rows has the focus.
// 0x0000000140C79C00
void sub_0000000140C79C00(Panel* pPanel)
{
    Panel* const pOverlay = sub_0000000140156960();
    if (!pOverlay)
        return;
    Prompts* const pPrompts = reinterpret_cast<Prompts*>(pOverlay->widget);
    if (!pPrompts)
        return;
    Widget* const pRow = AsRow(g_0000000141E076A8->group->pWidget);
    if (g_0000000141E076A8->group->pPanel == pPanel && pRow)
    {
        pPrompts->Set(0, String_1400357E0(Localize({ "ControllerPromptHire", 20 })));
        const char* const szSkills = Localize({ "ShowMercSkills", 14 });
        pPrompts->Set(2, String_1400357E0(String_0000000140B47220(Localize({ "ControllerPromptHoldFormatStringStandalone", 42 }), szSkills).pData));
    }
    else
    {
        pPrompts->Clear(0);
        pPrompts->Clear(2);
    }
}
