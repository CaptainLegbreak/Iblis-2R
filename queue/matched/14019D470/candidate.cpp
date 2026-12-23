unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

static __forceinline unsigned long long HashName_14019D470(const char* szName)
{
    return sub_00000001400649B0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Heap_14019D470
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_14019D470
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    Event_14019D470(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~Event_14019D470()
    {
        if (pData)
            reinterpret_cast<Heap_14019D470*>((char*)&g_0000000141A87F18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0

struct Manager_14019D470
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_14019D470* pEvent);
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

struct Unit_14019D470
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
static __forceinline bool SetPanel_14019D470(int nPanel, int nMode, bool bNotify)
{
    const bool bWasOpen = sub_00000001400A03E0(nPanel);
    if (g_0000000141E11688 && g_0000000141E11688->n5C == 1 && (nPanel == 0x1D || nPanel == 0x1E))
        return false;
    if (!sub_00000001400A0460(nPanel, nMode, true))
        return false;
    Unit_14019D470* pPlayer = reinterpret_cast<Unit_14019D470*>(sub_0000000140073B10(g_PlayerIndex));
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
        const unsigned long long nTarget = HashName_14019D470("PanelManager");
        Event_14019D470 tEvent(nTarget, nAction);
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), szName, strlen(szName) + 1);
        tEvent.bEnabled = true;
        if (g_0000000141EF6910)
            reinterpret_cast<Manager_14019D470*>(g_0000000141EF6910)->Send(&tEvent);
    }
    Manager_14019D470* pManager = reinterpret_cast<Manager_14019D470*>(g_0000000141EF6910);
    if (bWasOpen != bOpen)
        sub_000000014065CCD0(pManager->p0D0, false);
    return true;
}

struct Widget;
struct Message_14019D470
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    int* pData;                             // 0x10
};
extern unsigned char g_0000000141D67CD0;   // 0x0000000141D67CD0
static __forceinline unsigned char GetVersion_14019D470()
{
    if (sub_0000000140073B10(g_PlayerIndex))
    {
        const char* pUnit = reinterpret_cast<const char*>(sub_0000000140073B10(g_PlayerIndex));
        if (!pUnit)
            return 0;
        return pUnit[0x1BD];
    }
    return g_0000000141D67CD0;
}
void sub_000000014010F530(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x000000014010F530
void sub_000000014019E2D0(Widget* pThis, int nValue);   // 0x000000014019E2D0
void sub_00000001401485E0(char nCode, int nValue);   // 0x00000001401485E0
unsigned char DATATBLS_GetActFromLevel(unsigned char version, int level);   // 0x00000001402593D0
extern int g_0000000141D705D8;   // 0x0000000141D705D8
struct Waypoint_14019D470 { int nLevelId; int n04; };
extern Waypoint_14019D470 g_0000000141D705F0[];   // 0x0000000141D705F0
extern bool g_000000014198C06E;   // 0x000000014198C06E

// Handles the waypoint panel's messages: a tab, the close button and a choice of level.
// 0x000000014019D470
void sub_000000014019D470(Widget* pThis, Message_14019D470* pEvent)
{
    const unsigned char nVersion = GetVersion_14019D470();
    switch (pEvent->nAction)
    {
    case 0xCEB2CC255C18D304ull:
        sub_000000014019E2D0(pThis, *pEvent->pData);
        break;
    case 0x5F721683806067AAull:
        SetPanel_14019D470(0x13, PANEL_CLOSE, false);
        break;
    case 0x563881B7AF78DE22ull:
        if (!pEvent->pData)
        {
            g_0000000141D705D8 = -1;
            break;
        }
        const int nChoice = *pEvent->pData;
        g_0000000141D705D8 = nChoice;
        if (nChoice != -1)
        {
            const int nLevelId = g_0000000141D705F0[nChoice].nLevelId;
            DATATBLS_GetActFromLevel(nVersion, nLevelId);
            g_000000014198C06E = true;
            SetPanel_14019D470(0x13, PANEL_CLOSE, false);
            sub_00000001401485E0(0x4B, nLevelId);
            sub_000000014010F530(0x8B7, nullptr, nullptr, nullptr, false);
        }
        break;
    }
}
