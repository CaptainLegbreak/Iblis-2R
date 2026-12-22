unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

static __forceinline unsigned long long HashName_140177040(const char* szName)
{
    return sub_00000001400649B0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Heap_140177040
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

struct Event_140177040
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    Event_140177040(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~Event_140177040()
    {
        if (pData)
            reinterpret_cast<Heap_140177040*>(g_0000000141A87F18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0

struct Manager_140177040
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140177040* pEvent);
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

struct Unit_140177040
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
static __forceinline bool SetPanel_140177040(int nPanel, int nMode, bool bNotify)
{
    const bool bWasOpen = sub_00000001400A03E0(nPanel);
    if (g_0000000141E11688 && g_0000000141E11688->n5C == 1 && (nPanel == 0x1D || nPanel == 0x1E))
        return false;
    if (!sub_00000001400A0460(nPanel, nMode, true))
        return false;
    Unit_140177040* pPlayer = reinterpret_cast<Unit_140177040*>(sub_0000000140073B10(g_PlayerIndex));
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
        const unsigned long long nTarget = HashName_140177040("PanelManager");
        Event_140177040 tEvent(nTarget, nAction);
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), szName, strlen(szName) + 1);
        tEvent.bEnabled = true;
        if (g_0000000141EF6910)
            reinterpret_cast<Manager_140177040*>(g_0000000141EF6910)->Send(&tEvent);
    }
    Manager_140177040* pManager = reinterpret_cast<Manager_140177040*>(g_0000000141EF6910);
    if (bWasOpen != bOpen)
        sub_000000014065CCD0(pManager->p0D0, false);
    return true;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
extern void* g_0000000141EDAFA0;   // 0x0000000141EDAFA0
extern void* g_0000000141EDB0C0;   // 0x0000000141EDB0C0
void sub_0000000140183680(void* pContext, void* pUnused, unsigned long long* pValue);   // 0x0000000140183680
void sub_000000014010F530(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x000000014010F530
void sub_00000001401768B0();   // 0x00000001401768B0
void sub_00000001401073B0(unsigned int nIndex);   // 0x00000001401073B0
void sub_000000014017FEB0(int nUnitId);   // 0x000000014017FEB0
struct Slot_140177040
{
    bool b0;                                // 0x00
    char unk0x01[0x0F];
};
extern Slot_140177040 g_0000000141E12221[];   // 0x0000000141E12221
extern int g_0000000141EDAEA4;   // 0x0000000141EDAEA4
extern int g_0000000141EDAF68;   // 0x0000000141EDAF68
extern int g_0000000141EDAF5C;   // 0x0000000141EDAF5C

// Drops the pending text of the vendor's window, and closes the window.
// 0x0000000140177040
bool sub_0000000140177040()
{
    const unsigned int nPlayer = g_PlayerIndex;
    g_0000000141E12221[nPlayer].b0 = false;
    sub_00000001401073B0(nPlayer);
    sub_000000014010F530(1, nullptr, nullptr, nullptr, false);
    sub_0000000140BB4BD0()->Free(g_0000000141EDB0C0);
    g_0000000141EDB0C0 = nullptr;
    unsigned long long nValue = 0;
    sub_0000000140183680(g_0000000141EF6918, nullptr, &nValue);
    g_0000000141EDAFA0 = nullptr;
    if (g_0000000141EDAEA4 == 9)
    {
        if (g_0000000141EDAF68 == 5)
        {
            sub_000000014017FEB0(g_0000000141EDAF5C);
            SetPanel_140177040(8, PANEL_CLOSE, true);
        }
        else
            sub_00000001401768B0();
        return true;
    }
    g_0000000141EDAEA4 = 2;
    const unsigned long long nTarget = HashName_140177040("VendorPanelMessage");
    const unsigned long long nAction = HashName_140177040("ResetToIdle");
    Event_140177040 tEvent(nTarget, nAction);
    if (g_0000000141EF6910)
        reinterpret_cast<Manager_140177040*>(g_0000000141EF6910)->Send(&tEvent);
    return true;
}
