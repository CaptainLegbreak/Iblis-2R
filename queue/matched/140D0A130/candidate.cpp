unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

static __forceinline unsigned long long HashName_140D0A130(const char* szName)
{
    return sub_00000001400649B0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Heap_140D0A130
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_140D0A130
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    Event_140D0A130(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~Event_140D0A130()
    {
        if (pData)
            reinterpret_cast<Heap_140D0A130*>((char*)&g_0000000141A87F18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0

struct Manager_140D0A130
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140D0A130* pEvent);
    char pad008[0xD0 - 0x08];
    void* p0D0;                             // 0x0D0
    char pad0D8;
    bool bD9;                               // 0x0D9
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Unit;
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

struct Unit_140D0A130
{
    int nType;                              // 0x000
    char unk0x004[0x04];
    unsigned int nId;                       // 0x008
    int nMode;                              // 0x00C
    char unk0x010[0x124 - 0x10];
    unsigned int nFlags;                    // 0x124
    unsigned int nFlags2;                   // 0x128
};

bool sub_00000001400A03E0(int nPanel);   // 0x00000001400A03E0
bool sub_00000001400A0460(int nPanel, int nMode, bool bNotify);   // 0x00000001400A0460
void sub_000000014009FEC0(int nPanel);   // 0x000000014009FEC0
void sub_00000001400A01D0(int nPanel);   // 0x00000001400A01D0
const char* sub_00000001400A0720(int);   // 0x00000001400A0720
void sub_000000014065CCD0(void*, bool);   // 0x000000014065CCD0
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
void sub_00000001400A0CA0(bool bOpen, bool bNotify);   // 0x00000001400A0CA0
void sub_00000001400A0A80(bool bOpen, bool bNotify);   // 0x00000001400A0A80
void sub_000000014008F9E0(int nValue);   // 0x000000014008F9E0
struct Settings_077F30
{
    char pad000[0x5C];
    unsigned char n5C;                      // 0x05C
};
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688
extern bool g_0000000141ECE2D8[32];   // 0x0000000141ECE2D8

enum
{
    PANEL_OPEN,
    PANEL_CLOSE,
    PANEL_TOGGLE
};

// Opens, closes or toggles a panel, remembers its state while the player is alive, and tells the panel manager.
static __forceinline bool SetPanel_140D0A130(int nPanel, int nMode, bool bNotify)
{
    const bool bWasOpen = sub_00000001400A03E0(nPanel);
    if (g_0000000141E11688 && g_0000000141E11688->n5C == 1 && (nPanel == 0x1D || nPanel == 0x1E))
        return false;
    if (!sub_00000001400A0460(nPanel, nMode, true))
        return false;
    Unit_140D0A130* pPlayer = reinterpret_cast<Unit_140D0A130*>(sub_0000000140073B10(g_PlayerIndex));
    const bool bAlive = pPlayer && pPlayer->nType == 0 && !(pPlayer->nFlags & 0x10000) && pPlayer->nMode != 0 && pPlayer->nMode != 0x11;
    switch (nMode)
    {
    case PANEL_OPEN:
        if (bAlive | !pPlayer)
            g_0000000141ECE2D8[nPanel] = true;
        break;
    case PANEL_CLOSE:
        g_0000000141ECE2D8[nPanel] = false;
        break;
    case PANEL_TOGGLE:
        if (bAlive | !pPlayer || nPanel == 5)
            g_0000000141ECE2D8[nPanel] = !bWasOpen;
        break;
    }
    const bool bOpen = sub_00000001400A03E0(nPanel);
    if (!bWasOpen && bOpen)
        sub_000000014009FEC0(nPanel);
    else if (bWasOpen && !bOpen)
        sub_00000001400A01D0(nPanel);
    if (bWasOpen != bOpen && !g_0000000141EBE4B7)
    {
        switch (nPanel)
        {
        case 11:
        case 13:
        case 22:
        case 24:
        case 25:
            sub_000000014008F9E0(bOpen ? 3 : 0);
            break;
        case 1:
        case 4:
            sub_00000001400A0A80(bOpen, bNotify);
            break;
        case 2:
        case 14:
        case 15:
        case 19:
        case 21:
        case 30:
            sub_00000001400A0CA0(bOpen, bNotify);
            break;
        }
    }
    const char* szName = sub_00000001400A0720(nPanel);
    if (szName)
    {
        const char* szAction;
        unsigned long long nHash;
        if (bOpen)
        {
            nHash = 0xaf64024c86022d1eull;
            szAction = "OpenPanel";
        }
        else
        {
            nHash = 0xaf63fe4c86022652ull;
            szAction = "ClosePanel";
        }
        const unsigned long long nAction = sub_00000001400649B0(szAction + 1, nHash);
        const unsigned long long nTarget = HashName_140D0A130("PanelManager");
        Event_140D0A130 tEvent(nTarget, nAction);
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), szName, strlen(szName) + 1);
        tEvent.bEnabled = true;
        if (g_0000000141EF6910)
            reinterpret_cast<Manager_140D0A130*>(g_0000000141EF6910)->Send(&tEvent);
    }
    Manager_140D0A130* pManager = reinterpret_cast<Manager_140D0A130*>(g_0000000141EF6910);
    if (bWasOpen != bOpen)
        sub_000000014065CCD0(pManager->p0D0, false);
    return true;
}

struct EnumType_000000014014D5A0
{
    char aUnknown000[0x10];
    EnumType_000000014014D5A0* pBase;       // 0x10
};
struct Widget;
struct Widget_140D0A130
{
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09(bool bValue);
    virtual void V10(bool bValue);
    virtual EnumType_000000014014D5A0* GetType();   // slot 11
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    char unk0x008[0x50 - 0x08];
    bool b50;                               // 0x050
    bool bVisible;                          // 0x051
    char unk0x052[0x58 - 0x52];
    Widget_140D0A130** ppChildren;                 // 0x058
    unsigned long long nChildren;           // 0x060
    char unk0x068[0x160 - 0x68];
    Widget_140D0A130* pRelated;                    // 0x160
    Widget_140D0A130* p168;                        // 0x168
};
Widget* sub_000000014068FC60(UI* pManager, const char* szName);   // 0x000000014068FC60
static __forceinline Widget_140D0A130* GetChildPanel_140D0A130(const char* szName)
{
    return g_0000000141EF6910 ? reinterpret_cast<Widget_140D0A130*>(sub_000000014068FC60(g_0000000141EF6910, szName)) : nullptr;
}
static __forceinline void ForChildren_140D0A130(Widget_140D0A130* pWidget)
{
    Widget_140D0A130** ppEnd = pWidget->ppChildren + pWidget->nChildren;
    for (Widget_140D0A130** ppChild = pWidget->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->b50)
            (*ppChild)->V06();
    }
}
struct Widget_14066E520;
struct Screen_14066E520;
Widget_14066E520* sub_000000014066E520(Screen_14066E520* pThis);   // 0x000000014066E520
struct Registry;
struct SelectionWidget_14065D670;
void sub_000000014065D670(Registry* p, SelectionWidget_14065D670* active, SelectionWidget_14065D670* related);   // 0x000000014065D670
Widget* UI_FindDescendantByName(Widget* root, const char* name);   // 0x0000000140667600
EnumType_000000014014D5A0* sub_0000000140688240();   // 0x0000000140688240
struct Owner_688CF0;
void sub_0000000140688CF0(Owner_688CF0* p, float ratio, bool manual);   // 0x0000000140688CF0
struct Root_140D0A130
{
    char unk0x00[0xB8];
    bool bHandled;                          // 0xB8
    bool bB9;                               // 0xB9
    char unk0xBA[0xD0 - 0xBA];
    char* pD0;                              // 0xD0
};

static __forceinline bool IsA_140D0A130(Widget_140D0A130* pWidget, EnumType_000000014014D5A0* pWanted)
{
    for (EnumType_000000014014D5A0* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

static __forceinline void Select_140D0A130(char* pInput, Widget_140D0A130* pWidget)
{
    if (!pWidget)
        return;
    Widget_140D0A130* pRelated = pWidget->pRelated;
    if (!pRelated)
        pRelated = static_cast<Widget_140D0A130*>(((void*)sub_000000014066E520((Screen_14066E520*)(reinterpret_cast<Widget*>(pWidget)))));
    Registry* pRegistry = reinterpret_cast<Registry*>(pInput + 0x180);
    pWidget->pRelated = pRelated;
    sub_000000014065D670(pRegistry, reinterpret_cast<SelectionWidget_14065D670*>(pWidget), reinterpret_cast<SelectionWidget_14065D670*>(pRelated));
    *reinterpret_cast<Widget_140D0A130**>(pInput + 0x198) = pWidget;
}

// Takes the selection when the switcher is up, hides the message panel and moves the scroll bar to its end.
// 0x0000000140D0A130
void sub_0000000140D0A130(Widget_140D0A130* pThis)
{
    if (g_0000000141EBE4B7)
    {
        Widget_140D0A130* pSwitcher = GetChildPanel_140D0A130("UISwitcher");
        if (pSwitcher && pSwitcher->bVisible)
        {
            SetPanel_140D0A130(9, PANEL_CLOSE, true);
            Select_140D0A130(reinterpret_cast<Root_140D0A130*>(g_0000000141EF6910)->pD0, pThis);
        }
    }
    Widget_140D0A130* pMessages = GetChildPanel_140D0A130("HUDMessagePanel");
    if (pMessages)
    {
        pMessages->V09(false);
        pMessages->V10(false);
    }
    pThis->p168->V23();
    ForChildren_140D0A130(pThis);
    Widget_140D0A130* pBar = reinterpret_cast<Widget_140D0A130*>(UI_FindDescendantByName(reinterpret_cast<Widget*>(pThis), "ScrollBar"));
    if (pBar && IsA_140D0A130(pBar, sub_0000000140688240()))
        sub_0000000140688CF0(reinterpret_cast<Owner_688CF0*>(pBar), 1.0f, true);
}
