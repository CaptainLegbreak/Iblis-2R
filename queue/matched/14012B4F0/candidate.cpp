unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

static __forceinline unsigned long long HashName_14012B4F0(const char* szName)
{
    return sub_000000014005FAB0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

#include <intrin.h>
extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Heap_14012B4F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_14012B4F0
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData;
    bool bEnabled;

    Event_14012B4F0(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
        bEnabled = true;
        pData = nullptr;
    }

    ~Event_14012B4F0()
    {
        if (pData)
            reinterpret_cast<Heap_14012B4F0*>((char*)&g_0000000141998D18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0

struct Manager_14012B4F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_14012B4F0* pEvent);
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

struct Unit_14012B4F0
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

enum
{
    PANEL_OPEN,
    PANEL_CLOSE,
    PANEL_TOGGLE
};

// The event that says that a panel opened or closed, made whole in each arm.
inline Event_14012B4F0 MakePanelEvent(bool bOpen)
{
    if (bOpen)
        return Event_14012B4F0(HashName_14012B4F0("PanelManager"), HashName_14012B4F0("OpenPanel"));
    return Event_14012B4F0(HashName_14012B4F0("PanelManager"), HashName_14012B4F0("ClosePanel"));
}

// Opens, closes or toggles a panel, remembers its state while the player is alive, and tells the panel manager.
static __forceinline bool SetPanel_14012B4F0(int nPanel, int nMode, bool bNotify)
{
    const bool bWasOpen = IsFeatureEnabled(nPanel);
    if (!sub_000000014008FC90(nPanel, nMode, true))
        return false;
    Unit_14012B4F0* pPlayer = reinterpret_cast<Unit_14012B4F0*>(sub_000000014006B290(g_PlayerIndex));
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
    const char* szName = sub_000000014008FF60(nPanel);
    if (szName)
    {
        Event_14012B4F0 tEvent = MakePanelEvent(bOpen);
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), szName, strlen(szName) + 1);
        tEvent.bEnabled = true;
        if (g_0000000141E076A8)
            reinterpret_cast<Manager_14012B4F0*>(g_0000000141E076A8)->Send(&tEvent);
    }
    Manager_14012B4F0* pManager = reinterpret_cast<Manager_14012B4F0*>(g_0000000141E076A8);
    if (bWasOpen != bOpen)
        sub_00000001405ED370(pManager->p0D0, false);
    return true;
}

extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
struct Slot_00000001415222E0
{
    char aData[0x1C8];
};
void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0
extern Slot_00000001415222E0 g_0000000141E9ACD0[];   // 0x0000000141E9ACD0

struct Initializer_14012B4F0
{
    Initializer_14012B4F0()
    {
        sub_0000000140135760();
        atexit(sub_00000001415222E0);
    }
};

// The HD UI takes a panel key while nothing holds the shared slot and its 0xD9 flag is set.
__forceinline bool CanTakeKey_14012B4F0()
{
    static Initializer_14012B4F0 s_tInit;
    if (*(int*)g_0000000141E9ACD0)
        return false;
    Manager_14012B4F0* pManager = reinterpret_cast<Manager_14012B4F0*>(g_0000000141E076A8);
    return pManager && pManager->bD9;
}

struct Pair_141DDF158
{
    float fX;
    float fY;
};
extern Pair_141DDF158 g_0000000141DDF158;   // 0x0000000141DDF158
extern int g_0000000141DE117C;   // 0x0000000141DE117C

// Toggles panel 0xA; closing it forgets its point.
// 0x000000014012B4F0
void sub_000000014012B4F0()
{
    if (g_0000000141DCF25F && !CanTakeKey_14012B4F0())
        return;
    SetPanel_14012B4F0(0xA, PANEL_TOGGLE, true);
    if (!IsFeatureEnabled(0xA) && g_0000000141DE117C)
        g_0000000141DDF158 = { 0, 0 };
}
