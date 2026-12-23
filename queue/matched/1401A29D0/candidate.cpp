unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

static __forceinline unsigned long long HashName_1401A29D0(const char* szName)
{
    return sub_00000001400649B0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Heap_1401A29D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_1401A29D0
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    Event_1401A29D0(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~Event_1401A29D0()
    {
        if (pData)
            reinterpret_cast<Heap_1401A29D0*>((char*)&g_0000000141A87F18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0

struct Manager_1401A29D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_1401A29D0* pEvent);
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

struct Unit_1401A29D0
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
extern int g_00000001419D4468;   // 0x00000001419D4468
extern int g_00000001419D416C;   // 0x00000001419D416C
extern int g_0000000141EC1650;   // 0x0000000141EC1650
extern int g_0000000141EC1648;   // 0x0000000141EC1648
extern char g_0000000141EBE5C6;   // 0x0000000141EBE5C6
extern char g_0000000141EBE5C7;   // 0x0000000141EBE5C7
struct SlotFlag_0000000141E12221 { bool value; char unknown[15]; };
extern SlotFlag_0000000141E12221 g_0000000141E12221[];   // 0x0000000141E12221
void sub_00000001401073B0(unsigned int nSlot);   // 0x00000001401073B0
void sub_00000001400A1070(int, int);   // 0x00000001400A1070
bool sub_00000001400A1550(bool bA, bool bB);   // 0x00000001400A1550
void sub_000000014017FEB0(int);   // 0x000000014017FEB0
extern int g_0000000141EDAF5C;   // 0x0000000141EDAF5C
extern int g_0000000141EDAEA4;   // 0x0000000141EDAEA4
extern int g_0000000141EDB0CC;   // 0x0000000141EDB0CC
extern int g_0000000141EDB0C8;   // 0x0000000141EDB0C8
void sub_00000001401A2970();   // 0x00000001401A2970
extern bool g_0000000141ECE2D8[];   // 0x0000000141ECE2D8

enum
{
    PANEL_OPEN,
    PANEL_CLOSE,
    PANEL_TOGGLE
};

// Opens, closes or toggles a panel, remembers its state while the player is alive, and tells the panel manager.
static __forceinline bool SetPanel_1401A29D0(int nPanel, int nMode, bool bNotify)
{
    const bool bWasOpen = sub_00000001400A03E0(nPanel);
    if (!sub_00000001400A0460(nPanel, nMode, true))
        return false;
    Unit_1401A29D0* pPlayer = reinterpret_cast<Unit_1401A29D0*>(sub_0000000140073B10(g_PlayerIndex));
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
        const unsigned long long nTarget = HashName_1401A29D0("PanelManager");
        Event_1401A29D0 tEvent(nTarget, nAction);
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), szName, strlen(szName) + 1);
        tEvent.bEnabled = true;
        if (g_0000000141EF6910)
            reinterpret_cast<Manager_1401A29D0*>(g_0000000141EF6910)->Send(&tEvent);
    }
    Manager_1401A29D0* pManager = reinterpret_cast<Manager_1401A29D0*>(g_0000000141EF6910);
    if (bWasOpen != bOpen)
        sub_000000014065CCD0(pManager->p0D0, false);
    return true;
}

// Resets the input state of a player slot.
static __forceinline void ResetSlot_1401A29D0(unsigned int nSlot)
{
    g_00000001419D4468 = 0x10;
    g_00000001419D416C = 0x10;
    g_0000000141EC1650 = 0;
    g_0000000141EC1648 = 0;
    g_0000000141EBE5C6 = 0;
    g_0000000141E12221[nSlot].value = false;
    g_0000000141EBE5C7 = 0;
    sub_00000001401073B0(nSlot);
}

// Opens panel 0xD in place of the others and resets the player's input, or falls back when it is refused.
// 0x00000001401A29D0
void sub_00000001401A29D0()
{
    sub_00000001400A1550(false, false);
    g_0000000141EDB0CC = 1;
    if (SetPanel_1401A29D0(0xD, PANEL_OPEN, true))
        ResetSlot_1401A29D0(g_PlayerIndex);
    else
    {
        if (g_0000000141EDB0C8)
        {
            g_0000000141EDAEA4 = 0;
            sub_000000014017FEB0(g_0000000141EDAF5C);
            sub_00000001400A1070(8, 0);
        }
        sub_00000001401A2970();
    }
}
