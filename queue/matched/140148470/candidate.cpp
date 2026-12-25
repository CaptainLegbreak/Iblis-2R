unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

static __forceinline unsigned long long HashName_140148470(const char* szName)
{
    return sub_000000014005FAB0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Heap_140148470
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140148470
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData;
    bool bEnabled;

    Event_140148470(unsigned long long nTargetName, unsigned long long nActionName)
    {
        pData = nullptr;
        bEnabled = true;
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~Event_140148470()
    {
        if (pData)
            reinterpret_cast<Heap_140148470*>(&g_0000000141998D18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0

struct Manager_140148470
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140148470* pEvent);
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

struct Unit_140148470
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
inline Event_140148470 MakePanelEvent(bool bOpen)
{
    if (bOpen)
        return Event_140148470(HashName_140148470("PanelManager"), HashName_140148470("OpenPanel"));
    return Event_140148470(HashName_140148470("PanelManager"), HashName_140148470("ClosePanel"));
}

// Opens, closes or toggles a panel, remembers its state while the player is alive, and tells the panel manager.
static __forceinline bool SetPanel_140148470(int nPanel, int nMode, bool bNotify)
{
    const bool bWasOpen = g_0000000141DDF000[nPanel];
    if (g_0000000141D22448 && g_0000000141D22448->n5C == 1 && (nPanel == 0x1D || nPanel == 0x1E))
        return false;
    if (!sub_000000014008FC90(nPanel, nMode, true))
        return false;
    Unit_140148470* pPlayer = reinterpret_cast<Unit_140148470*>(sub_000000014006B290(g_PlayerIndex));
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
        Event_140148470 tEvent = MakePanelEvent(bOpen);
//
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), szName, strlen(szName) + 1);
        tEvent.bEnabled = true;
        if (g_0000000141E076A8)
            reinterpret_cast<Manager_140148470*>(g_0000000141E076A8)->Send(&tEvent);
    }
    Manager_140148470* pManager = reinterpret_cast<Manager_140148470*>(g_0000000141E076A8);
    if (bWasOpen != bOpen)
        sub_00000001405ED370(pManager->p0D0, false);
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
extern void* g_0000000141DEBD30;   // 0x0000000141DEBD30
extern void* g_0000000141DEBE58;   // 0x0000000141DEBE58
struct IdObjectMap_1400DD120;
void sub_000000014014ED20(IdObjectMap_1400DD120& tMap, void* pUnread, const void* pValue);   // 0x000000014014ED20
// iblis: differs the callee never reads its second parameter; here it is passed as a plain null
void SOUNDINST_PlaySound(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
void NPCMENU_BuildNpcMenu();   // 0x0000000140147D10
void sub_00000001400E98D0(unsigned int nIndex);   // 0x00000001400E98D0
void sub_000000014014DB10(int nUnitId);   // 0x000000014014DB10
struct SlotFlag_0000000141D22FE1
{
    unsigned char bActive;
    unsigned char aUnknown[15];
};
extern SlotFlag_0000000141D22FE1 g_0000000141D22FE1[];   // 0x0000000141D22FE1
extern int g_0000000141DEBC34;   // 0x0000000141DEBC34
extern int g_0000000141DEBCF8;   // 0x0000000141DEBCF8
extern int g_0000000141DEBCEC;   // 0x0000000141DEBCEC

// Drops the pending text of the vendor's window, and closes the window.
// 0x0000000140148470
bool sub_0000000140148470()
{
    const unsigned int nPlayer = g_PlayerIndex;
    g_0000000141D22FE1[nPlayer].bActive = 0;
    sub_00000001400E98D0(nPlayer);
    SOUNDINST_PlaySound(1, nullptr, nullptr, nullptr, false);
    sub_0000000140B3AC60()->Free(g_0000000141DEBE58);
    g_0000000141DEBE58 = nullptr;
    unsigned long long nValue = 0;
    sub_000000014014ED20(*(IdObjectMap_1400DD120*)g_0000000141E076B0, nullptr, &nValue);
    g_0000000141DEBD30 = nullptr;
    if (g_0000000141DEBC34 == 9)
    {
        if (g_0000000141DEBCF8 == 5)
        {
            sub_000000014014DB10(g_0000000141DEBCEC);
            SetPanel_140148470(8, PANEL_CLOSE, true);
        }
        else
            NPCMENU_BuildNpcMenu();
        return true;
    }
    g_0000000141DEBC34 = 2;
    {
        const unsigned long long nTarget = HashName_140148470("VendorPanelMessage");
        const unsigned long long nAction = HashName_140148470("ResetToIdle");
        Event_140148470 tEvent(nTarget, nAction);
        if (g_0000000141E076A8)
            reinterpret_cast<Manager_140148470*>(g_0000000141E076A8)->Send(&tEvent);
    }
    return true;
}
