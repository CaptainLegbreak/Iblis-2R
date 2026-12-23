unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

static __forceinline unsigned long long HashName_140CB7DD0(const char* szName)
{
    return sub_00000001400649B0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Heap_140CB7DD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_140CB7DD0
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    Event_140CB7DD0(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~Event_140CB7DD0()
    {
        if (pData)
            reinterpret_cast<Heap_140CB7DD0*>((char*)&g_0000000141A87F18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0

struct Manager_140CB7DD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140CB7DD0* pEvent);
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

struct Unit_140CB7DD0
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
static __forceinline bool SetPanel_140CB7DD0(int nPanel, int nMode, bool bNotify)
{
    const bool bWasOpen = sub_00000001400A03E0(nPanel);
    if (g_0000000141E11688 && g_0000000141E11688->n5C == 1 && (nPanel == 0x1D || nPanel == 0x1E))
        return false;
    if (!sub_00000001400A0460(nPanel, nMode, true))
        return false;
    Unit_140CB7DD0* pPlayer = reinterpret_cast<Unit_140CB7DD0*>(sub_0000000140073B10(g_PlayerIndex));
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
        const unsigned long long nTarget = HashName_140CB7DD0("PanelManager");
        Event_140CB7DD0 tEvent(nTarget, nAction);
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), szName, strlen(szName) + 1);
        tEvent.bEnabled = true;
        if (g_0000000141EF6910)
            reinterpret_cast<Manager_140CB7DD0*>(g_0000000141EF6910)->Send(&tEvent);
    }
    Manager_140CB7DD0* pManager = reinterpret_cast<Manager_140CB7DD0*>(g_0000000141EF6910);
    if (bWasOpen != bOpen)
        sub_000000014065CCD0(pManager->p0D0, false);
    return true;
}

struct Widget_140CB7DD0
{
    virtual void V00();
    virtual void V01();
    virtual void Update();                  // slot 2
    char unk0x008[0x50 - 0x08];
    bool b50;                               // 0x050
    bool bVisible;                          // 0x051
    char unk0x052[0x58 - 0x52];
    Widget_140CB7DD0** ppChildren;                 // 0x058
    unsigned long long nChildren;           // 0x060
    char unk0x068[0x168 - 0x68];
    int nAct;                               // 0x168
};
struct Level_140CB7DD0 { char unk0x000[0x1F8]; int nLevelId; };
struct RoomEx_140CB7DD0 { char unk0x00[0x90]; Level_140CB7DD0* pLevel; };
struct Room_140CB7DD0 { char unk0x00[0x18]; RoomEx_140CB7DD0* pRoomEx; };
struct D2ActiveRoomStrc;
struct D2UnitStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
unsigned char DATATBLS_GetActFromLevel(unsigned char version, int level);   // 0x00000001402593D0
struct Manager_0000000140CB7440;
void sub_0000000140CB7520(Manager_0000000140CB7440* pManager, int nValue);   // 0x0000000140CB7520
extern unsigned char g_0000000141D67CD0;   // 0x0000000141D67CD0

static __forceinline unsigned char GetVersion_140CB7DD0()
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

static __forceinline int GetAct_140CB7DD0(unsigned char nVersion)
{
    int nAct = 0;
    Unit* pUnit = sub_0000000140073B10(g_PlayerIndex);
    if (pUnit)
    {
        Room_140CB7DD0* pRoom = reinterpret_cast<Room_140CB7DD0*>(UNITS_GetRoom(reinterpret_cast<D2UnitStrc*>(pUnit)));
        if (pRoom)
        {
            int nLevelId = pRoom->pRoomEx->pLevel->nLevelId;
            if (nLevelId)
                nAct = DATATBLS_GetActFromLevel(nVersion, nLevelId);
        }
    }
    return nAct;
}

static __forceinline void UpdateChildren_140CB7DD0(Widget_140CB7DD0* pWidget)
{
    if (!pWidget->b50)
        return;
    Widget_140CB7DD0** ppEnd = pWidget->ppChildren + pWidget->nChildren;
    for (Widget_140CB7DD0** ppChild = pWidget->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->b50)
            (*ppChild)->Update();
    }
}

// Shows the act the local player is in, or closes panel 14 once the player is dead or panel 0x11 is open.
// 0x0000000140CB7DD0
void sub_0000000140CB7DD0(Widget_140CB7DD0* pThis)
{
    unsigned char nVersion = GetVersion_140CB7DD0();
    Unit_140CB7DD0* pUnit = reinterpret_cast<Unit_140CB7DD0*>(sub_0000000140073B10(g_PlayerIndex));
    if (pUnit && pUnit->nMode != 0x11 && !sub_00000001400A03E0(0x11))
    {
        int nAct = pThis->nAct;
        if (nAct == -1)
            nAct = GetAct_140CB7DD0(nVersion);
        sub_0000000140CB7520(reinterpret_cast<Manager_0000000140CB7440*>(pThis), nAct);
    }
    else
        SetPanel_140CB7DD0(14, PANEL_CLOSE, false);
    UpdateChildren_140CB7DD0(pThis);
}
