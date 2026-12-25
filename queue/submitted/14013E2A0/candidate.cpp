unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

static __forceinline unsigned long long HashName_14013E2A0(const char* szName)
{
    return sub_000000014005FAB0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

#include <intrin.h>
extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Heap_14013E2A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_14013E2A0
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    Event_14013E2A0(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~Event_14013E2A0()
    {
        if (pData)
            reinterpret_cast<Heap_14013E2A0*>((char*)&g_0000000141998D18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0

struct Manager_14013E2A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_14013E2A0* pEvent);
    char pad008[0xB8 - 0x08];
    bool bB8;                               // 0x0B8
    bool bB9;                               // 0x0B9
    char pad0BA[0xD0 - 0xBA];
    void* p0D0;                             // 0x0D0
    char pad0D8;
    bool bD9;                               // 0x0D9
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Unit;
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
extern int g_PlayerIndex;   // 0x0000000141DD2314

struct Unit_14013E2A0
{
    int nType;                              // 0x000
    char unk0x004[0x0C - 0x04];
    int nMode;                              // 0x00C
    char unk0x010[0x124 - 0x10];
    unsigned int nFlags;                    // 0x124
};

extern bool g_0000000141DDF000[];   // 0x0000000141DDF000
inline bool IsFeatureEnabled(int nId) { return g_0000000141DDF000[nId]; }
bool sub_000000014008FC90(int nPanel, int nMode, bool bNotify);   // 0x000000014008FC90
void sub_000000014008F820(int nPanel);   // 0x000000014008F820
void sub_000000014008FB30(int nPanel);   // 0x000000014008FB30
const char* sub_000000014008FF60(int);   // 0x000000014008FF60
void sub_00000001405ED370(void*, bool);   // 0x00000001405ED370
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
void sub_00000001400800A0(int nState);   // 0x00000001400800A0
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
struct Map_1400932B0;
struct Table_1670A0;
unsigned char sub_00000001400932B0(const Map_1400932B0* pMap, unsigned long long nKey);   // 0x00000001400932B0
void sub_0000000140138BC0(Table_1670A0*, unsigned long long);   // 0x0000000140138BC0
struct D2UnitStrc;
struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
struct Level_14013E2A0
{
    char pad000[0x1F8];
    int nLevelId;                           // 0x1F8
};
struct RoomEx_14013E2A0
{
    char pad000[0x90];
    Level_14013E2A0* pLevel;                      // 0x090
};
struct Room_14013E2A0
{
    char pad000[0x18];
    RoomEx_14013E2A0* pRoomEx;                    // 0x018
};

enum
{
    PANEL_OPEN,
    PANEL_CLOSE,
    PANEL_TOGGLE
};

// Opens, closes or toggles a panel, remembers its state while the player is alive, and tells the panel manager.
static __forceinline bool SetPanel_14013E2A0(int nPanel, int nMode, bool bNotify)
{
    const bool bWasOpen = IsFeatureEnabled(nPanel);
    if (!sub_000000014008FC90(nPanel, nMode, true))
        return false;
    Unit_14013E2A0* pPlayer = reinterpret_cast<Unit_14013E2A0*>(sub_000000014006B290(g_PlayerIndex));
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
        if (bAlive | !pPlayer)
            g_0000000141DDF000[nPanel] = !bWasOpen;
        break;
    }
    const bool bOpen = IsFeatureEnabled(nPanel);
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
            _ReadWriteBarrier();   // non-original: keeps the branch, which the original has where the compiler makes two cmovs
        }
        const unsigned long long nAction = sub_000000014005FAB0(szAction + 1, nHash);
        const unsigned long long nTarget = HashName_14013E2A0("PanelManager");
        Event_14013E2A0 tEvent(nTarget, nAction);
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), szName, strlen(szName) + 1);
        tEvent.bEnabled = true;
        if (g_0000000141E076A8)
            reinterpret_cast<Manager_14013E2A0*>(g_0000000141E076A8)->Send(&tEvent);
    }
    Manager_14013E2A0* pManager = reinterpret_cast<Manager_14013E2A0*>(g_0000000141E076A8);
    if (bWasOpen != bOpen)
        sub_00000001405ED370(pManager->p0D0, false);
    return true;
}

// Whether the room lies in one of the five towns.
static __forceinline bool IsTown_14013E2A0(D2ActiveRoomStrc* pRoom)
{
    if (pRoom)
    {
        switch (reinterpret_cast<Room_14013E2A0*>(pRoom)->pRoomEx->pLevel->nLevelId)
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
// 0x000000014013E2A0
bool sub_000000014013E2A0()
{
    if (sub_00000001400932B0(static_cast<const Map_1400932B0*>(g_0000000141E076B0), 0x5C084B9ABBD8DF60ull))
    {
        if (IsTown_14013E2A0(UNITS_GetRoom(reinterpret_cast<D2UnitStrc*>(sub_000000014006B290(g_PlayerIndex)))))
            SetPanel_14013E2A0(0x18, PANEL_OPEN, true);
        else
            sub_0000000140138BC0(static_cast<Table_1670A0*>(g_0000000141E076B0), 0x5C084B9ABBD8DF60ull);
        return true;
    }
    return false;
}
