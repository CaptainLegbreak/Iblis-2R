// A loot filter panel opens: writes its title, and with a controller opens the overlay and hands the inventory its texts.
extern "C" unsigned long long __cdecl strlen(const char* szText);
extern "C" void* __cdecl memcpy(void* pDest, const void* pSource, unsigned long long nSize);
#pragma intrinsic(strlen)
inline unsigned long long Length_140CFC320(const char* szText)
{
    return *szText ? strlen(szText) : 0;
}
struct IAllocator_415AEB00 { virtual void Slot0(); virtual void* Allocate(unsigned long long, unsigned long long); virtual void Slot2(); virtual void Slot3(); virtual void Free(void*); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x00000001400649B0
inline unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_00000001400649B0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
inline unsigned long long HashName(const char* szName)
{
    return sub_00000001400649B0(szName, 0xCBF29CE484222325ull);
}
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
struct Event_140CFC320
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
    virtual void Send(Event_140CFC320* pEvent);
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

inline void Send(Event_140CFC320* pEvent)
{
    if (g_0000000141EF6910)
        g_0000000141EF6910->Send(pEvent);
    if (pEvent->pData)
        (&g_0000000141A87F18)->Free(pEvent->pData);
}

// Asks the panel manager to do something with a panel.
__forceinline void PanelEvent_140CFC320(Event_140CFC320& tEvent, const char* szEvent, const char* szPanel,
                                unsigned long long nSize)
{
    auto nEvent = HashName(szEvent);
    auto nManager = HashName("PanelManager");
    tEvent.pData = nullptr;
    tEvent.bOwned = true;
    tEvent.nManager = nManager;
    tEvent.nEvent = nEvent;
    sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), szPanel, nSize);
    tEvent.bOwned = true;
    Send(&tEvent);
}
#define OPEN_PANEL(tEvent, szPanel) PanelEvent_140CFC320(tEvent, "OpenPanel", szPanel, sizeof(szPanel))
#define CLOSE_PANEL(tEvent, szPanel) PanelEvent_140CFC320(tEvent, "ClosePanel", szPanel, sizeof(szPanel))
#define UNLOAD_PANEL(tEvent, szPanel) PanelEvent_140CFC320(tEvent, "UnloadPanel", szPanel, sizeof(szPanel))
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
    bool visible;                           // 0x51
    char pad52[6];
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
// A string with a 16-byte buffer of its own; the top bit of its capacity marks storage it does not own.
struct String_140CFC320
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    explicit String_140CFC320(const char* szText)
    {
        sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), szText, Length_140CFC320(szText));
    }
    ~String_140CFC320()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
struct Text_140CFC320 : Widget
{
    char pad68[0x88 - 0x68];
    char tText[0x28];                       // 0x88
};
struct Panel_1406770C0
{
    void sub_00000001406770C0();   // 0x00000001406770C0
};
struct Slot_1400FF080;
extern Slot_1400FF080 g_0000000141EDAEBC[10];   // 0x0000000141EDAEBC
struct Panel_140CFC320 : Widget
{
    char pad68[0x168 - 0x68];
    Slot_1400FF080* pSlots;                 // 0x168
};
struct Inventory_140CFC320 : Widget
{
    char pad68[0x434 - 0x68];
    int nPage;                              // 0x434
};
struct Key_140CFC320
{
    int nId;                                // 0x00
    bool bFlag;                             // 0x04
    Key_140CFC320() : bFlag(false) {}
};
void sub_0000000140CFCC50(Panel_140CFC320* pPanel);   // 0x0000000140CFCC50
void* sub_0000000140172100();   // 0x0000000140172100
const char* sub_00000001400765A0(void* pItem);   // 0x00000001400765A0
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667550
// iblis: differs the root and the found child are widgets here
WidgetType* sub_0000000140675C90();   // 0x0000000140675C90
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
Widget* sub_000000014018B0C0();   // 0x000000014018B0C0
void sub_000000014018A890(Widget* root, int value);   // 0x000000014018A890
void sub_000000014018A500(Widget* root);   // 0x000000014018A500
struct Panel_14018A2F0;
struct String_14018A2F0;
struct Slot_14018A2F0;
struct Key_14018A2F0;
void sub_000000014018A3E0(Panel_14018A2F0* pThis, String_14018A2F0* pName, Slot_14018A2F0* pSlot, Key_14018A2F0* pKey);   // 0x000000014018A3E0
void sub_0000000140CFCA00(Panel_140CFC320* pPanel);   // 0x0000000140CFCA00

// Whether a widget's type is, or derives from, the wanted one.
inline Widget* As_140CFC320(Widget* pWidget, WidgetType* pWanted)
{
    for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
    {
        if (pType == pWanted)
            return pWidget;
    }
    return nullptr;
}

inline void Show_140CFC320(Widget* pInventory, const String_140CFC320& tName, const String_140CFC320& tText, const Key_140CFC320& tKey)
{
    sub_000000014018A3E0(reinterpret_cast<Panel_14018A2F0*>(pInventory), (String_14018A2F0*)&tName, (Slot_14018A2F0*)&tText, (Key_14018A2F0*)&tKey);
}

// 0x0000000140CFC320
void sub_0000000140CFC320(Panel_140CFC320* pPanel)
{
    pPanel->pSlots = g_0000000141EDAEBC;
    sub_0000000140CFCC50(pPanel);
    const char* szText = sub_00000001400765A0(sub_0000000140172100());
    Widget* pChild = UI_FindDescendantByName(pPanel, "Title");
    if (pChild)
    {
        Text_140CFC320* pTitle = static_cast<Text_140CFC320*>(As_140CFC320(pChild, sub_0000000140675C90()));
        if (pTitle)
        {
            reinterpret_cast<String_140035890*>(pTitle->tText)->assign(szText, Length_140CFC320(szText));
            reinterpret_cast<Panel_1406770C0*>(pTitle)->sub_00000001406770C0();
        }
    }
    if (g_0000000141EBE4B7)
    {
        {
            Event_140CFC320 tEvent;
            OPEN_PANEL(tEvent, "ControllerOverlay");
        }
        Inventory_140CFC320* pInventory = static_cast<Inventory_140CFC320*>(sub_000000014018B0C0());
        if (pInventory)
        {
            sub_000000014018A890(pInventory, pInventory->nPage);
            sub_000000014018A500(pInventory);
            Show_140CFC320(pInventory, String_140CFC320(pPanel->name), String_140CFC320(szText), Key_140CFC320());
        }
        sub_0000000140CFCA00(pPanel);
    }
    for (Widget* pChild : *pPanel)
        if (pChild->active)
            pChild->OnActivate();
}
