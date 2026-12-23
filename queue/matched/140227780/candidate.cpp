unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

static __forceinline unsigned long long HashName_140227780(const char* szName)
{
    return sub_00000001400649B0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Heap_140227780
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_140227780
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    Event_140227780(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~Event_140227780()
    {
        if (pData)
            reinterpret_cast<Heap_140227780*>((char*)&g_0000000141A87F18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0

struct Manager_140227780
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140227780* pEvent);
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

struct Unit_140227780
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
static __forceinline bool SetPanel_140227780(int nPanel, int nMode, bool bNotify)
{
    const bool bWasOpen = sub_00000001400A03E0(nPanel);
    if (g_0000000141E11688 && g_0000000141E11688->n5C == 1 && (nPanel == 0x1D || nPanel == 0x1E))
        return false;
    if (!sub_00000001400A0460(nPanel, nMode, true))
        return false;
    Unit_140227780* pPlayer = reinterpret_cast<Unit_140227780*>(sub_0000000140073B10(g_PlayerIndex));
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
        const unsigned long long nTarget = HashName_140227780("PanelManager");
        Event_140227780 tEvent(nTarget, nAction);
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), szName, strlen(szName) + 1);
        tEvent.bEnabled = true;
        if (g_0000000141EF6910)
            reinterpret_cast<Manager_140227780*>(g_0000000141EF6910)->Send(&tEvent);
    }
    Manager_140227780* pManager = reinterpret_cast<Manager_140227780*>(g_0000000141EF6910);
    if (bWasOpen != bOpen)
        sub_000000014065CCD0(pManager->p0D0, false);
    return true;
}

struct Widget;
void sub_00000001406678E0(Widget* panel, void* event);   // 0x00000001406678E0
void sub_0000000140227E70();   // 0x0000000140227E70
void sub_00000001402280E0();   // 0x00000001402280E0
void sub_00000001402287F0(Widget* root, bool enabled);   // 0x00000001402287F0
struct Widget_140228350;
struct Message_140228350;
void sub_0000000140228350(Widget_140228350* pThis, Message_140228350* pEvent);   // 0x0000000140228350
struct PanelEvent_140227780
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
};
struct Root_140227780
{
    char unk0x00[0xB8];
    bool bHandled;                          // 0xB8
};

// Handles the panel's messages: a button's three actions, and one message of its own.
// 0x0000000140227780
void sub_0000000140227780(Widget* pThis, PanelEvent_140227780* pEvent)
{
    switch (pEvent->nTarget)
    {
    case 0x4AE067C6248B6042ull:
        sub_0000000140228350((Widget_140228350*)pThis, (Message_140228350*)pEvent);
        return;
    case 0x85B4EC198D19AA27ull:
        switch (pEvent->nAction)
        {
        case 0x5E8250FB85D64C23ull:
            SetPanel_140227780(0x19, PANEL_CLOSE, true);
            if (g_0000000141EF6910)
                reinterpret_cast<Root_140227780*>(g_0000000141EF6910)->bHandled = true;
            return;
        case 0xE15788E4B9B8A6F7ull:
            sub_00000001402287F0(pThis, true);
            return;
        case 0xFA0C605F107FC998ull:
            sub_0000000140227E70();
            sub_00000001402280E0();
            return;
        }
        return;
    }
    sub_00000001406678E0(pThis, pEvent);
}
