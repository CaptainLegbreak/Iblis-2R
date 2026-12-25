// A loot filter panel opens: writes its title, and with a controller opens the overlay and hands the inventory its texts.
extern "C" unsigned long long __cdecl strlen(const char* szText);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(strlen)
inline unsigned long long Length_140C79500(const char* szText)
{
    return *szText ? strlen(szText) : 0;
}
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void* Allocate(unsigned long long, unsigned long long); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x000000014005FAB0
inline unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
inline unsigned long long HashName(const char* szName)
{
    return sub_000000014005FAB0(szName, 0xCBF29CE484222325ull);
}
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct Event_140C79500
{
    unsigned long long nManager;            // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bOwned;                            // 0x18
};
struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140C79500* pEvent);
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

inline void Send(Event_140C79500* pEvent)
{
    if (g_0000000141E076A8)
        g_0000000141E076A8->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141998D18)->Free(pEvent->pData);
}

// Asks the panel manager to do something with a panel.
__forceinline void PanelEvent_140C79500(Event_140C79500& tEvent, const char* szEvent, const char* szPanel,
                                unsigned long long nSize)
{
    auto nEvent = HashName(szEvent);
    auto nManager = HashName("PanelManager");
    tEvent.pData = nullptr;
    tEvent.bOwned = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), szPanel, nSize);
    tEvent.bOwned = true;
    Send(&tEvent);
}
#define OPEN_PANEL(tEvent, szPanel) PanelEvent_140C79500(tEvent, "OpenPanel", szPanel, sizeof(szPanel))
#define CLOSE_PANEL(tEvent, szPanel) PanelEvent_140C79500(tEvent, "ClosePanel", szPanel, sizeof(szPanel))
#define UNLOAD_PANEL(tEvent, szPanel) PanelEvent_140C79500(tEvent, "UnloadPanel", szPanel, sizeof(szPanel))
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

    const char* name;                       // 0x08
    char pad10[0x50 - 0x10];
    bool active;                            // 0x50
    char pad52[6];
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
// A string with a 16-byte buffer of its own; the top bit of its capacity marks storage it does not own.
struct String_140C79500
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    explicit String_140C79500(const char* szText)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), szText, Length_140C79500(szText));
    }
    ~String_140C79500()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
struct Text_140C79500 : Widget
{
    char pad68[0x88 - 0x68];
    char tText[0x28];                       // 0x88
};
struct Panel_140607800
{
    void sub_0000000140607800();   // 0x0000000140607800
};
struct Slot_1400E2E50;
extern Slot_1400E2E50 g_0000000141DEBC4C[10];   // 0x0000000141DEBC4C
struct Panel_140C79500 : Widget
{
    char pad68[0x168 - 0x68];
    Slot_1400E2E50* pSlots;                 // 0x168
};
struct Inventory_140C79500 : Widget
{
    char pad68[0x434 - 0x68];
    int nPage;                              // 0x434
};
struct Key_140C79500
{
    int nId;                                // 0x00
    bool bFlag;                             // 0x04
    Key_140C79500() : bFlag(false) {}
};
void sub_0000000140C79E50(Panel_140C79500* pPanel);   // 0x0000000140C79E50
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
void* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nIndex, unsigned int nUnitId, unsigned int nUnitType);   // 0x0000000140067470
// iblis: differs the look-up takes the list, the index, the id and the type (the matched body)
extern int g_0000000141DEBCEC;   // 0x0000000141DEBCEC
extern int g_0000000141DEBCF0;   // 0x0000000141DEBCF0
const char* CUNIT_GetUnitName(void* pItem);   // 0x000000014006C9C0
// iblis: differs the same function, seen through the types this unit uses
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7C10
// iblis: differs the root and the found child are widgets here
WidgetType* sub_00000001406063D0();   // 0x00000001406063D0
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
Widget* sub_0000000140156960();   // 0x0000000140156960
void sub_0000000140156130(Widget* root, int value);   // 0x0000000140156130
void sub_0000000140155DA0(Widget* root);   // 0x0000000140155DA0
struct Panel_140155B90;
struct String_140155B90;
struct Slot_140155B90;
struct Key_140155B90;
void sub_0000000140155C80(Panel_140155B90* pThis, String_140155B90* pName, Slot_140155B90* pSlot, Key_140155B90* pKey);   // 0x0000000140155C80
void sub_0000000140C79C00(Panel_140C79500* pPanel);   // 0x0000000140C79C00

// Whether a widget's type is, or derives from, the wanted one.
inline Widget* As_140C79500(Widget* pWidget, WidgetType* pWanted)
{
    for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
    {
        if (pType == pWanted)
            return pWidget;
    }
    return nullptr;
}

inline void Show_140C79500(Widget* pInventory, const String_140C79500& tName, const String_140C79500& tText, const Key_140C79500& tKey)
{
    sub_0000000140155C80(reinterpret_cast<Panel_140155B90*>(pInventory), (String_140155B90*)&tName, (Slot_140155B90*)&tText, (Key_140155B90*)&tKey);
}

// 0x0000000140C79500
void sub_0000000140C79500(Panel_140C79500* pPanel)
{
    pPanel->pSlots = g_0000000141DEBC4C;
    sub_0000000140C79E50(pPanel);
    const char* szText = CUNIT_GetUnitName(g_0000000141DEBCF0 ? sub_0000000140067470(&g_0000000141DCF310[1], g_0000000141DEBCEC & 0x7F, g_0000000141DEBCEC, 1) : nullptr);
    Widget* pChild = UI_FindDescendantByName(pPanel, "Title");
    if (pChild)
    {
        Text_140C79500* pTitle = static_cast<Text_140C79500*>(As_140C79500(pChild, sub_00000001406063D0()));
        if (pTitle)
        {
            reinterpret_cast<String_1400357E0*>(pTitle->tText)->assign(szText, Length_140C79500(szText));
            reinterpret_cast<Panel_140607800*>(pTitle)->sub_0000000140607800();
        }
    }
    if (g_0000000141DCF25F)
    {
        {
            Event_140C79500 tEvent;
            OPEN_PANEL(tEvent, "ControllerOverlay");
        }
        Inventory_140C79500* pInventory = static_cast<Inventory_140C79500*>(sub_0000000140156960());
        if (pInventory)
        {
            sub_0000000140156130(pInventory, pInventory->nPage);
            sub_0000000140155DA0(pInventory);
            Show_140C79500(pInventory, String_140C79500(pPanel->name), String_140C79500(szText), Key_140C79500());
        }
        sub_0000000140C79C00(pPanel);
    }
    for (Widget* pChild : *pPanel)
        if (pChild->active)
            pChild->OnActivate();
}
