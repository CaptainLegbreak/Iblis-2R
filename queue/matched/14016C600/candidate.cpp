unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

static __forceinline unsigned long long HashName_14016C600(const char* szName)
{
    return sub_00000001400649B0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Heap_14016C600
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_14016C600
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    Event_14016C600(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~Event_14016C600()
    {
        if (pData)
            reinterpret_cast<Heap_14016C600*>((char*)&g_0000000141A87F18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0

struct Manager_14016C600
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_14016C600* pEvent);
    char pad008[0xB8 - 0x08];
    bool bB8;                               // 0x0B8
    bool bB9;                               // 0x0B9
    char pad0BA[0xD0 - 0xBA];
    void* p0D0;                             // 0x0D0
    char pad0D8;
    bool bD9;                               // 0x0D9
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Unit;
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

struct Unit_14016C600
{
    int nType;                              // 0x000
    char unk0x004[0x0C - 0x04];
    int nMode;                              // 0x00C
    char unk0x010[0x124 - 0x10];
    unsigned int nFlags;                    // 0x124
};

bool sub_00000001400A03E0(int nPanel);   // 0x00000001400A03E0
bool sub_00000001400A0460(int nPanel, int nMode, bool bNotify);   // 0x00000001400A0460
void sub_000000014009FEC0(int nPanel);   // 0x000000014009FEC0
void sub_00000001400A01D0(int nPanel);   // 0x00000001400A01D0
const char* sub_00000001400A0720(int);   // 0x00000001400A0720
void sub_000000014065CCD0(void*, bool);   // 0x000000014065CCD0
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
void sub_000000014008F9E0(int nState);   // 0x000000014008F9E0
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
struct Map_1400A3BB0;
struct Table_1670A0;
unsigned char sub_00000001400A3BB0(const Map_1400A3BB0* pMap, unsigned long long nKey);   // 0x00000001400A3BB0
void sub_00000001401670A0(Table_1670A0*, unsigned long long);   // 0x00000001401670A0
struct D2UnitStrc;
struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
struct Level_14016C600
{
    char pad000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct RoomEx_14016C600
{
    char pad000[0x90];
    Level_14016C600* pLevel;                      // 0x090
};
struct Room_14016C600
{
    char pad000[0x18];
    RoomEx_14016C600* pRoomEx;                    // 0x018
};
extern bool g_0000000141ECE2D8[];   // 0x0000000141ECE2D8

enum
{
    PANEL_OPEN,
    PANEL_CLOSE,
    PANEL_TOGGLE
};

// Opens, closes or toggles a panel, remembers its state while the player is alive, and tells the panel manager.
static __forceinline bool SetPanel_14016C600(int nPanel, int nMode, bool bNotify)
{
    const bool bWasOpen = sub_00000001400A03E0(nPanel);
    if (!sub_00000001400A0460(nPanel, nMode, true))
        return false;
    Unit_14016C600* pPlayer = reinterpret_cast<Unit_14016C600*>(sub_0000000140073B10(g_PlayerIndex));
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
        if (bAlive | !pPlayer)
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
        const unsigned long long nTarget = HashName_14016C600("PanelManager");
        Event_14016C600 tEvent(nTarget, nAction);
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), szName, strlen(szName) + 1);
        tEvent.bEnabled = true;
        if (g_0000000141EF6910)
            reinterpret_cast<Manager_14016C600*>(g_0000000141EF6910)->Send(&tEvent);
    }
    Manager_14016C600* pManager = reinterpret_cast<Manager_14016C600*>(g_0000000141EF6910);
    if (bWasOpen != bOpen)
        sub_000000014065CCD0(pManager->p0D0, false);
    return true;
}

// Whether the room lies in one of the five towns.
static __forceinline bool IsTown_14016C600(D2ActiveRoomStrc* pRoom)
{
    if (pRoom)
    {
        switch (reinterpret_cast<Room_14016C600*>(pRoom)->pRoomEx->pLevel->nLevelId)
        {
        case 1:
        case 40:
        case 75:
        case 103:
        case 109:
            return true;
        }
    }
    return false;
}

// Opens panel 0x18 in town, and only forwards the event elsewhere.
// 0x000000014016C600
bool sub_000000014016C600()
{
    if (sub_00000001400A3BB0(static_cast<const Map_1400A3BB0*>(g_0000000141EF6918), 0x5C084B9ABBD8DF60ull))
    {
        if (IsTown_14016C600(UNITS_GetRoom(reinterpret_cast<D2UnitStrc*>(sub_0000000140073B10(g_PlayerIndex)))))
            SetPanel_14016C600(0x18, PANEL_OPEN, true);
        else
            sub_00000001401670A0(static_cast<Table_1670A0*>(g_0000000141EF6918), 0x5C084B9ABBD8DF60ull);
        return true;
    }
    return false;
}
