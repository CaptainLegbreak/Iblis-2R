unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

static __forceinline unsigned long long HashName_1402293A0(const char* szName)
{
    return sub_00000001400649B0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Heap_1402293A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

struct Event_1402293A0
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    Event_1402293A0(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~Event_1402293A0()
    {
        if (pData)
            reinterpret_cast<Heap_1402293A0*>(g_0000000141A87F18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0

struct Manager_1402293A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_1402293A0* pEvent);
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

struct Unit_1402293A0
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
static __forceinline bool SetPanel_1402293A0(int nPanel, int nMode, bool bNotify)
{
    const bool bWasOpen = sub_00000001400A03E0(nPanel);
    if (g_0000000141E11688 && g_0000000141E11688->n5C == 1 && (nPanel == 0x1D || nPanel == 0x1E))
        return false;
    if (!sub_00000001400A0460(nPanel, nMode, true))
        return false;
    Unit_1402293A0* pPlayer = reinterpret_cast<Unit_1402293A0*>(sub_0000000140073B10(g_PlayerIndex));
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
        const unsigned long long nTarget = HashName_1402293A0("PanelManager");
        Event_1402293A0 tEvent(nTarget, nAction);
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), szName, strlen(szName) + 1);
        tEvent.bEnabled = true;
        if (g_0000000141EF6910)
            reinterpret_cast<Manager_1402293A0*>(g_0000000141EF6910)->Send(&tEvent);
    }
    Manager_1402293A0* pManager = reinterpret_cast<Manager_1402293A0*>(g_0000000141EF6910);
    if (bWasOpen != bOpen)
        sub_000000014065CCD0(pManager->p0D0, false);
    return true;
}

struct EnumType_000000014014D5A0;
struct Widget;
struct Widget_1402293A0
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
    Widget_1402293A0** ppChildren;                 // 0x058
    unsigned long long nChildren;           // 0x060
    char unk0x068[0x170 - 0x68];
    struct Owner_140686CC0* p170;           // 0x170
};
struct Owner_140686CC0
{
    void sub_0000000140686CC0(bool bClearCount);   // 0x0000000140686CC0
};
extern float g_0000000141EDE590;   // 0x0000000141EDE590
struct Root_1402293A0
{
    char unk0x00[0xB8];
    bool bHandled;                          // 0xB8
    bool bB9;                               // 0xB9
    char unk0xBA[0xD0 - 0xBA];
    char* pD0;                              // 0xD0
};
Widget* sub_000000014068FC60(UI* pManager, const char* szName);   // 0x000000014068FC60
static __forceinline Widget_1402293A0* GetChildPanel_1402293A0(const char* szName)
{
    return g_0000000141EF6910 ? reinterpret_cast<Widget_1402293A0*>(sub_000000014068FC60(g_0000000141EF6910, szName)) : nullptr;
}
static __forceinline void ForChildren_1402293A0(Widget_1402293A0* pWidget)
{
    Widget_1402293A0** ppEnd = pWidget->ppChildren + pWidget->nChildren;
    for (Widget_1402293A0** ppChild = pWidget->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->b50)
            (*ppChild)->V07();
    }
}

static __forceinline bool IsLoading_1402293A0()
{
    if (g_0000000141EF6910)
        return reinterpret_cast<Root_1402293A0*>(g_0000000141EF6910)->bB9;
    return g_0000000141EDE590 > 0.0f;
}

// Closes panel 0x17 and the friends list, then closes the children.
// 0x00000001402293A0
void sub_00000001402293A0(Widget_1402293A0* pThis)
{
    if (IsLoading_1402293A0())
        SetPanel_1402293A0(0x17, PANEL_CLOSE, true);
    if (GetChildPanel_1402293A0("FriendsListPanel"))
    {
        const unsigned long long nAction = HashName_1402293A0("ClosePanel");
        const unsigned long long nTarget = HashName_1402293A0("PanelManager");
        Event_1402293A0 tEvent(nTarget, nAction);
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), "FriendsListPanel", sizeof("FriendsListPanel"));
        tEvent.bEnabled = true;
        if (g_0000000141EF6910)
            reinterpret_cast<Manager_1402293A0*>(g_0000000141EF6910)->Send(&tEvent);
    }
    pThis->p170->sub_0000000140686CC0(true);
    ForChildren_1402293A0(pThis);
}
