unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

static __forceinline unsigned long long HashName_140161FD0(const char* szName)
{
    return sub_000000014005FAB0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Heap_140161FD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140161FD0
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData;
    bool bEnabled;

    Event_140161FD0(unsigned long long nTargetName, unsigned long long nActionName)
    {
        pData = nullptr;
        bEnabled = true;
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~Event_140161FD0()
    {
        if (pData)
            reinterpret_cast<Heap_140161FD0*>((char*)&g_0000000141998D18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0

struct Manager_140161FD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140161FD0* pEvent);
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

struct Unit_140161FD0
{
    int nType;                              // 0x000
    char unk0x004[0x04];
    unsigned int nId;                       // 0x008
    int nMode;                              // 0x00C
    char unk0x010[0x124 - 0x10];
    unsigned int nFlags;                    // 0x124
    unsigned int nFlags2;                   // 0x128
};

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

// The event that says that a panel opened or closed, made whole in each arm.
inline Event_140161FD0 MakePanelEvent(bool bOpen)
{
    if (bOpen)
        return Event_140161FD0(HashName_140161FD0("PanelManager"), HashName_140161FD0("OpenPanel"));
    return Event_140161FD0(HashName_140161FD0("PanelManager"), HashName_140161FD0("ClosePanel"));
}

// Opens, closes or toggles a panel, remembers its state while the player is alive, and tells the panel manager.
static __forceinline bool SetPanel_140161FD0(int nPanel, int nMode, bool bNotify)
{
    const bool bWasOpen = g_0000000141DDF000[nPanel];
    if (g_0000000141D22448 && g_0000000141D22448->n5C == 1 && (nPanel == 0x1D || nPanel == 0x1E))
        return false;
    if (!sub_000000014008FC90(nPanel, nMode, true))
        return false;
    Unit_140161FD0* pPlayer = reinterpret_cast<Unit_140161FD0*>(sub_000000014006B290(g_PlayerIndex));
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
    const bool bOpen = g_0000000141DDF000[nPanel];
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
        Event_140161FD0 tEvent = MakePanelEvent(bOpen);
//
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), szName, strlen(szName) + 1);
        tEvent.bEnabled = true;
        if (g_0000000141E076A8)
            reinterpret_cast<Manager_140161FD0*>(g_0000000141E076A8)->Send(&tEvent);
    }
    Manager_140161FD0* pManager = reinterpret_cast<Manager_140161FD0*>(g_0000000141E076A8);
    if (bWasOpen != bOpen)
        sub_00000001405ED370(pManager->p0D0, false);
    return true;
}

struct Widget;
struct Message_140161FD0
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    int* pData;                             // 0x10
};
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF
static __forceinline unsigned char GetVersion_140161FD0()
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
void sub_00000001400F0180(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
void sub_0000000140162DC0(Widget* pThis, int nValue);   // 0x0000000140162DC0
void sub_0000000140120D50(const void* pPacket, int nSize);   // 0x0000000140120D50
#pragma pack(push, 1)
struct Packet_140161FD0
{
    unsigned char nCode;                    // 0x00
    int nLevelId;                           // 0x01
};
#pragma pack(pop)
inline void Send_140161FD0(Packet_140161FD0 tPacket) { sub_0000000140120D50(&tPacket, sizeof(tPacket)); }
unsigned char DATATBLS_GetActFromLevel(unsigned char version, int level);   // 0x0000000140212520
extern int g_0000000141C813D0;   // 0x0000000141C813D0
struct Waypoint_140161FD0 { int nLevelId; int n04; };
extern Waypoint_140161FD0 g_0000000141C813F0[];   // 0x0000000141C813F0
extern bool g_000000014189D08E;   // 0x000000014189D08E

// Handles the waypoint panel's messages: a tab, the close button and a choice of level.
// 0x0000000140161FD0
void sub_0000000140161FD0(Widget* pThis, Message_140161FD0* pEvent)
{
    const unsigned char nVersion = GetVersion_140161FD0();
    switch (pEvent->nAction)
    {
    case 0xCEB2CC255C18D304ull:
        sub_0000000140162DC0(pThis, *pEvent->pData);
        break;
    case 0x5F721683806067AAull:
        SetPanel_140161FD0(0x13, PANEL_CLOSE, false);
        break;
    case 0x563881B7AF78DE22ull:
        if (!pEvent->pData)
        {
            g_0000000141C813D0 = -1;
            break;
        }
        const int nChoice = *pEvent->pData;
        g_0000000141C813D0 = nChoice;
        if (nChoice != -1)
        {
            const int nLevelId = g_0000000141C813F0[nChoice].nLevelId;
            DATATBLS_GetActFromLevel(nVersion, nLevelId);
            g_000000014189D08E = true;
            SetPanel_140161FD0(0x13, PANEL_CLOSE, false);
            Packet_140161FD0 tPacket = { 0x4B, nLevelId }; sub_0000000140120D50(&tPacket, sizeof(tPacket));
            sub_00000001400F0180(0x8B7, nullptr, nullptr, nullptr, false);
        }
        break;
    }
}
