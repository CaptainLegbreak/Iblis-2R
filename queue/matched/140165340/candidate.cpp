unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

static __forceinline unsigned long long HashName_140165340(const char* szName)
{
    return sub_000000014005FAB0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

#include <intrin.h>
extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Heap_140165340
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140165340
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    Event_140165340(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~Event_140165340()
    {
        if (pData)
            reinterpret_cast<Heap_140165340*>((char*)&g_0000000141998D18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0

struct Manager_140165340
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140165340* pEvent);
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

struct Unit_140165340
{
    int nType;                              // 0x000
    char unk0x004[0x0C - 0x04];
    int nMode;                              // 0x00C
    char unk0x010[0x124 - 0x10];
    unsigned int nFlags;                    // 0x124
};

bool sub_000000014008FC90(int nPanel, int nMode, bool bNotify);   // 0x000000014008FC90
void sub_000000014008F820(int nPanel);   // 0x000000014008F820
void sub_000000014008FB30(int nPanel);   // 0x000000014008FB30
const char* sub_000000014008FF60(int);   // 0x000000014008FF60
void sub_00000001405ED370(void*, bool);   // 0x00000001405ED370
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
void sub_00000001400800A0(int nState);   // 0x00000001400800A0
extern int g_00000001418E5488;   // 0x00000001418E5488
extern int g_00000001418E518C;   // 0x00000001418E518C
extern int g_0000000141DD2378;   // 0x0000000141DD2378
extern int g_0000000141DD2370;   // 0x0000000141DD2370
extern char g_0000000141DCF2EE;   // 0x0000000141DCF2EE
extern char g_0000000141DCF2EF;   // 0x0000000141DCF2EF
struct SlotFlag_0000000141D22FE1 { bool value; char unknown[15]; };
extern SlotFlag_0000000141D22FE1 g_0000000141D22FE1[];   // 0x0000000141D22FE1
void sub_00000001400E98D0(unsigned int nSlot);   // 0x00000001400E98D0
void sub_00000001400909B0(int, int);   // 0x00000001400909B0
bool sub_0000000140090E20(bool bA, bool bB);   // 0x0000000140090E20
void sub_000000014014DB10(int);   // 0x000000014014DB10
extern int g_0000000141DEBCEC;   // 0x0000000141DEBCEC
extern int g_0000000141DEBC34;   // 0x0000000141DEBC34
extern int g_0000000141DEBE64;   // 0x0000000141DEBE64
extern int g_0000000141DEBE60;   // 0x0000000141DEBE60
void sub_00000001401652E0();   // 0x00000001401652E0
extern bool g_0000000141DDF000[];   // 0x0000000141DDF000
inline bool IsFeatureEnabled(int nId) { return g_0000000141DDF000[nId]; }

enum
{
    PANEL_OPEN,
    PANEL_CLOSE,
    PANEL_TOGGLE
};

// Opens, closes or toggles a panel, remembers its state while the player is alive, and tells the panel manager.
static __forceinline bool SetPanel_140165340(int nPanel, int nMode, bool bNotify)
{
    const bool bWasOpen = IsFeatureEnabled(nPanel);
    if (!sub_000000014008FC90(nPanel, nMode, true))
        return false;
    Unit_140165340* pPlayer = reinterpret_cast<Unit_140165340*>(sub_000000014006B290(g_PlayerIndex));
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
        const unsigned long long nTarget = HashName_140165340("PanelManager");
        Event_140165340 tEvent(nTarget, nAction);
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), szName, strlen(szName) + 1);
        tEvent.bEnabled = true;
        if (g_0000000141E076A8)
            reinterpret_cast<Manager_140165340*>(g_0000000141E076A8)->Send(&tEvent);
    }
    Manager_140165340* pManager = reinterpret_cast<Manager_140165340*>(g_0000000141E076A8);
    if (bWasOpen != bOpen)
        sub_00000001405ED370(pManager->p0D0, false);
    return true;
}

// Resets the input state of a player slot.
static __forceinline void ResetSlot_140165340(unsigned int nSlot)
{
    g_00000001418E5488 = 0x10;
    g_00000001418E518C = 0x10;
    g_0000000141DD2378 = 0;
    g_0000000141DD2370 = 0;
    g_0000000141DCF2EE = 0;
    g_0000000141D22FE1[nSlot].value = false;
    g_0000000141DCF2EF = 0;
    sub_00000001400E98D0(nSlot);
}

// Opens panel 0xD in place of the others and resets the player's input, or falls back when it is refused.
// 0x0000000140165340
void sub_0000000140165340()
{
    sub_0000000140090E20(false, false);
    g_0000000141DEBE64 = 1;
    if (SetPanel_140165340(0xD, PANEL_OPEN, true))
        ResetSlot_140165340(g_PlayerIndex);
    else
    {
        if (g_0000000141DEBE60)
        {
            g_0000000141DEBC34 = 0;
            sub_000000014014DB10(g_0000000141DEBCEC);
            sub_00000001400909B0(8, 0);
        }
        sub_00000001401652E0();
    }
}
