unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

static __forceinline unsigned long long HashName_140C87C90(const char* szName)
{
    return sub_000000014005FAB0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Heap_140C87C90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140C87C90
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    Event_140C87C90(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~Event_140C87C90()
    {
        if (pData)
            reinterpret_cast<Heap_140C87C90*>((char*)&g_0000000141998D18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0

struct Manager_140C87C90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140C87C90* pEvent);
    char pad008[0xD0 - 0x08];
    void* p0D0;                             // 0x0D0
    char pad0D8;
    bool bD9;                               // 0x0D9
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Unit;
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
extern int g_PlayerIndex;   // 0x0000000141DD2314

struct Unit_140C87C90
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
bool sub_000000014008FC90(int nPanel, int nMode, bool bNotify);   // 0x000000014008FC90
void sub_000000014008F820(int nPanel);   // 0x000000014008F820
void sub_000000014008FB30(int nPanel);   // 0x000000014008FB30
const char* sub_000000014008FF60(int);   // 0x000000014008FF60
void sub_00000001405ED370(void*, bool);   // 0x00000001405ED370
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
void sub_0000000140090600(bool bOpen, bool bNotify);   // 0x0000000140090600
void sub_0000000140090420(bool bOpen, bool bNotify);   // 0x0000000140090420
void sub_00000001400800A0(int nValue);   // 0x00000001400800A0
struct Settings_077F30
{
    char pad000[0x5C];
    unsigned char n5C;                      // 0x05C
};
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
extern bool g_0000000141DDF000[32];   // 0x0000000141DDF000

enum
{
    PANEL_OPEN,
    PANEL_CLOSE,
    PANEL_TOGGLE
};

// Opens, closes or toggles a panel, remembers its state while the player is alive, and tells the panel manager.
static __forceinline bool SetPanel_140C87C90(int nPanel, int nMode, bool bNotify)
{
    const bool bWasOpen = sub_00000001400A03E0(nPanel);
    if (g_0000000141D22448 && g_0000000141D22448->n5C == 1 && (nPanel == 0x1D || nPanel == 0x1E))
        return false;
    if (!sub_000000014008FC90(nPanel, nMode, true))
        return false;
    Unit_140C87C90* pPlayer = reinterpret_cast<Unit_140C87C90*>(sub_000000014006B290(g_PlayerIndex));
    const bool bAlive = pPlayer && pPlayer->nType == 0 && !(pPlayer->nFlags & 0x10000) && pPlayer->nMode != 0 && pPlayer->nMode != 0x11;
    switch (nMode)
    {
    case PANEL_OPEN:
        if (bAlive | !pPlayer)
            g_0000000141DDF000[nPanel] = true;
        break;
    case PANEL_CLOSE:
        g_0000000141DDF000[nPanel] = false;
        break;
    case PANEL_TOGGLE:
        if (bAlive | !pPlayer || nPanel == 5)
            g_0000000141DDF000[nPanel] = !bWasOpen;
        break;
    }
    const bool bOpen = sub_00000001400A03E0(nPanel);
    if (!bWasOpen && bOpen)
        sub_000000014008F820(nPanel);
    else if (bWasOpen && !bOpen)
        sub_000000014008FB30(nPanel);
    if (bWasOpen != bOpen && !g_0000000141DCF25F)
    {
        switch (nPanel)
        {
        case 11:
        case 13:
        case 22:
        case 24:
        case 25:
            sub_00000001400800A0(bOpen ? 3 : 0);
            break;
        case 1:
        case 4:
            sub_0000000140090420(bOpen, bNotify);
            break;
        case 2:
        case 14:
        case 15:
        case 19:
        case 21:
        case 30:
            sub_0000000140090600(bOpen, bNotify);
            break;
        }
    }
    const char* szName = sub_000000014008FF60(nPanel);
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
        const unsigned long long nAction = sub_000000014005FAB0(szAction + 1, nHash);
        const unsigned long long nTarget = HashName_140C87C90("PanelManager");
        Event_140C87C90 tEvent(nTarget, nAction);
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), szName, strlen(szName) + 1);
        tEvent.bEnabled = true;
        if (g_0000000141E076A8)
            reinterpret_cast<Manager_140C87C90*>(g_0000000141E076A8)->Send(&tEvent);
    }
    Manager_140C87C90* pManager = reinterpret_cast<Manager_140C87C90*>(g_0000000141E076A8);
    if (bWasOpen != bOpen)
        sub_00000001405ED370(pManager->p0D0, false);
    return true;
}

struct EnumType_0000000140122310
{
    char aUnknown000[0x10];
    EnumType_0000000140122310* pBase;       // 0x10
};
struct Widget;
struct Widget_140C87C90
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
    virtual EnumType_0000000140122310* GetType();   // slot 11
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
    Widget_140C87C90** ppChildren;                 // 0x058
    unsigned long long nChildren;           // 0x060
    char unk0x068[0x160 - 0x68];
    Widget_140C87C90* pRelated;                    // 0x160
    Widget_140C87C90* p168;                        // 0x168
};
Widget* sub_0000000140620140(UI* pManager, const char* szName);   // 0x0000000140620140
static __forceinline Widget_140C87C90* GetChildPanel_140C87C90(const char* szName)
{
    return g_0000000141E076A8 ? reinterpret_cast<Widget_140C87C90*>(sub_0000000140620140(g_0000000141E076A8, szName)) : nullptr;
}
static __forceinline void ForChildren_140C87C90(Widget_140C87C90* pWidget)
{
    Widget_140C87C90** ppEnd = pWidget->ppChildren + pWidget->nChildren;
    for (Widget_140C87C90** ppChild = pWidget->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->b50)
            (*ppChild)->V06();
    }
}
struct Widget_1405FEBE0;
struct Screen_1405FEBE0;
Widget_1405FEBE0* sub_00000001405FEBE0(Screen_1405FEBE0* pThis);   // 0x00000001405FEBE0
struct Registry;
struct SelectionWidget_1405EDCB0;
void sub_00000001405EDCB0(Registry* p, SelectionWidget_1405EDCB0* active, SelectionWidget_1405EDCB0* related);   // 0x00000001405EDCB0
Widget* UI_FindDescendantByName(Widget* root, const char* name);   // 0x00000001405F7CC0
EnumType_0000000140122310* sub_0000000140618850();   // 0x0000000140618850
struct Owner_688CF0;
void sub_0000000140619300(Owner_688CF0* p, float ratio, bool manual);   // 0x0000000140619300
struct Root_140C87C90
{
    char unk0x00[0xB8];
    bool bHandled;                          // 0xB8
    bool bB9;                               // 0xB9
    char unk0xBA[0xD0 - 0xBA];
    char* pD0;                              // 0xD0
};

static __forceinline bool IsA_140C87C90(Widget_140C87C90* pWidget, EnumType_0000000140122310* pWanted)
{
    for (EnumType_0000000140122310* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

static __forceinline void Select_140C87C90(char* pInput, Widget_140C87C90* pWidget)
{
    if (!pWidget)
        return;
    Widget_140C87C90* pRelated = pWidget->pRelated;
    if (!pRelated)
        pRelated = static_cast<Widget_140C87C90*>(((void*)sub_00000001405FEBE0((Screen_1405FEBE0*)(reinterpret_cast<Widget*>(pWidget)))));
    Registry* pRegistry = reinterpret_cast<Registry*>(pInput + 0x180);
    pWidget->pRelated = pRelated;
    sub_00000001405EDCB0(pRegistry, reinterpret_cast<SelectionWidget_1405EDCB0*>(pWidget), reinterpret_cast<SelectionWidget_1405EDCB0*>(pRelated));
    *reinterpret_cast<Widget_140C87C90**>(pInput + 0x198) = pWidget;
}

// Takes the selection when the switcher is up, hides the message panel and moves the scroll bar to its end.
// 0x0000000140C87C90
void sub_0000000140C87C90(Widget_140C87C90* pThis)
{
    if (g_0000000141DCF25F)
    {
        Widget_140C87C90* pSwitcher = GetChildPanel_140C87C90("UISwitcher");
        if (pSwitcher && pSwitcher->bVisible)
        {
            SetPanel_140C87C90(9, PANEL_CLOSE, true);
            Select_140C87C90(reinterpret_cast<Root_140C87C90*>(g_0000000141E076A8)->pD0, pThis);
        }
    }
    Widget_140C87C90* pMessages = GetChildPanel_140C87C90("HUDMessagePanel");
    if (pMessages)
    {
        pMessages->V09(false);
        pMessages->V10(false);
    }
    pThis->p168->V23();
    ForChildren_140C87C90(pThis);
    Widget_140C87C90* pBar = reinterpret_cast<Widget_140C87C90*>(UI_FindDescendantByName(reinterpret_cast<Widget*>(pThis), "ScrollBar"));
    if (pBar && IsA_140C87C90(pBar, sub_0000000140618850()))
        sub_0000000140619300(reinterpret_cast<Owner_688CF0*>(pBar), 1.0f, true);
}
