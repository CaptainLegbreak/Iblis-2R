unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

static __forceinline unsigned long long HashName_140C3CC50(const char* szName)
{
    return sub_000000014005FAB0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Heap_140C3CC50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140C3CC50
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    Event_140C3CC50(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~Event_140C3CC50()
    {
        if (pData)
            reinterpret_cast<Heap_140C3CC50*>((char*)&g_0000000141998D18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0

struct Manager_140C3CC50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140C3CC50* pEvent);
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

struct Unit_140C3CC50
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
static __forceinline bool SetPanel_140C3CC50(int nPanel, int nMode, bool bNotify)
{
    const bool bWasOpen = sub_00000001400A03E0(nPanel);
    if (g_0000000141D22448 && g_0000000141D22448->n5C == 1 && (nPanel == 0x1D || nPanel == 0x1E))
        return false;
    if (!sub_000000014008FC90(nPanel, nMode, true))
        return false;
    Unit_140C3CC50* pPlayer = reinterpret_cast<Unit_140C3CC50*>(sub_000000014006B290(g_PlayerIndex));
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
        const unsigned long long nTarget = HashName_140C3CC50("PanelManager");
        Event_140C3CC50 tEvent(nTarget, nAction);
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), szName, strlen(szName) + 1);
        tEvent.bEnabled = true;
        if (g_0000000141E076A8)
            reinterpret_cast<Manager_140C3CC50*>(g_0000000141E076A8)->Send(&tEvent);
    }
    Manager_140C3CC50* pManager = reinterpret_cast<Manager_140C3CC50*>(g_0000000141E076A8);
    if (bWasOpen != bOpen)
        sub_00000001405ED370(pManager->p0D0, false);
    return true;
}

struct Widget_140C3CC50
{
    virtual void V00();
    virtual void V01();
    virtual void Update();                  // slot 2
    char unk0x008[0x50 - 0x08];
    bool b50;                               // 0x050
    bool bVisible;                          // 0x051
    char unk0x052[0x58 - 0x52];
    Widget_140C3CC50** ppChildren;                 // 0x058
    unsigned long long nChildren;           // 0x060
    char unk0x068[0x168 - 0x68];
    int nAct;                               // 0x168
};
struct Level_140C3CC50 { char unk0x000[0x1F8]; int nLevelId; };
struct RoomEx_140C3CC50 { char unk0x00[0x90]; Level_140C3CC50* pLevel; };
struct Room_140C3CC50 { char unk0x00[0x18]; RoomEx_140C3CC50* pRoomEx; };
struct D2ActiveRoomStrc;
struct D2UnitStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
unsigned char DATATBLS_GetActFromLevel(unsigned char version, int level);   // 0x0000000140212520
struct Manager_0000000140C3C2C0;
void sub_0000000140C3C3A0(Manager_0000000140C3C2C0* pManager, int nValue);   // 0x0000000140C3C3A0
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF

static __forceinline unsigned char GetVersion_140C3CC50()
{
    if (sub_000000014006B290(g_PlayerIndex))
    {
        const char* pUnit = reinterpret_cast<const char*>(sub_000000014006B290(g_PlayerIndex));
        if (!pUnit)
            return 0;
        return pUnit[0x1BD];
    }
    return g_0000000141C78ABF;
}

static __forceinline int GetAct_140C3CC50(unsigned char nVersion)
{
    int nAct = 0;
    Unit* pUnit = sub_000000014006B290(g_PlayerIndex);
    if (pUnit)
    {
        Room_140C3CC50* pRoom = reinterpret_cast<Room_140C3CC50*>(UNITS_GetRoom(reinterpret_cast<D2UnitStrc*>(pUnit)));
        if (pRoom)
        {
            int nLevelId = pRoom->pRoomEx->pLevel->nLevelId;
            if (nLevelId)
                nAct = DATATBLS_GetActFromLevel(nVersion, nLevelId);
        }
    }
    return nAct;
}

static __forceinline void UpdateChildren_140C3CC50(Widget_140C3CC50* pWidget)
{
    if (!pWidget->b50)
        return;
    Widget_140C3CC50** ppEnd = pWidget->ppChildren + pWidget->nChildren;
    for (Widget_140C3CC50** ppChild = pWidget->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->b50)
            (*ppChild)->Update();
    }
}

// Shows the act the local player is in, or closes panel 14 once the player is dead or panel 0x11 is open.
// 0x0000000140C3CC50
void sub_0000000140C3CC50(Widget_140C3CC50* pThis)
{
    unsigned char nVersion = GetVersion_140C3CC50();
    Unit_140C3CC50* pUnit = reinterpret_cast<Unit_140C3CC50*>(sub_000000014006B290(g_PlayerIndex));
    if (pUnit && pUnit->nMode != 0x11 && !sub_00000001400A03E0(0x11))
    {
        int nAct = pThis->nAct;
        if (nAct == -1)
            nAct = GetAct_140C3CC50(nVersion);
        sub_0000000140C3C3A0(reinterpret_cast<Manager_0000000140C3C2C0*>(pThis), nAct);
    }
    else
        SetPanel_140C3CC50(14, PANEL_CLOSE, false);
    UpdateChildren_140C3CC50(pThis);
}
