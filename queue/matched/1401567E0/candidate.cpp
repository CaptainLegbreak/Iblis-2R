unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

static __forceinline unsigned long long HashName_1401567E0(const char* szName)
{
    return sub_00000001400649B0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Heap_1401567E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_1401567E0
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    Event_1401567E0(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~Event_1401567E0()
    {
        if (pData)
            reinterpret_cast<Heap_1401567E0*>((char*)&g_0000000141A87F18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0

struct Manager_1401567E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_1401567E0* pEvent);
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

struct Unit_1401567E0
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
extern "C" int __cdecl atexit(void (__cdecl* pfnFunc)());
void sub_00000001401619A0();   // 0x00000001401619A0
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415B0A60();   // 0x00000001415B0A60
struct Slot_00000001415B0A60
{
    char aData[0x1C8];
};
extern Slot_00000001415B0A60 g_0000000141F8A0E0[];   // 0x0000000141F8A0E0
struct Initializer_1401567E0
{
    Initializer_1401567E0()
    {
        sub_00000001401619A0();
        atexit(sub_00000001415B0A60);
    }
};
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
struct Pair_141ECE430 { int nA; int nB; };
extern Pair_141ECE430 g_0000000141ECE430;   // 0x0000000141ECE430
struct Setting_00000001400A4060;
struct Object_140824160;
Setting_00000001400A4060* sub_00000001400A85E0();   // 0x00000001400A85E0
int sub_0000000140823E40(void* pObject);   // 0x0000000140823E40
// iblis: differs the definition tail-calls the second stage, so its result is that stage's; this caller switches on it
void sub_0000000140824160(Object_140824160* pObject, int nValue);   // 0x0000000140824160
extern bool g_0000000141ECE2D8[];   // 0x0000000141ECE2D8

enum
{
    PANEL_OPEN,
    PANEL_CLOSE,
    PANEL_TOGGLE
};

// Opens, closes or toggles a panel, remembers its state while the player is alive, and tells the panel manager.
static __forceinline bool SetPanel_1401567E0(int nPanel, int nMode, bool bNotify)
{
    const bool bWasOpen = sub_00000001400A03E0(nPanel);
    if (!sub_00000001400A0460(nPanel, nMode, true))
        return false;
    Unit_1401567E0* pPlayer = reinterpret_cast<Unit_1401567E0*>(sub_0000000140073B10(g_PlayerIndex));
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
        const unsigned long long nTarget = HashName_1401567E0("PanelManager");
        Event_1401567E0 tEvent(nTarget, nAction);
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), szName, strlen(szName) + 1);
        tEvent.bEnabled = true;
        if (g_0000000141EF6910)
            reinterpret_cast<Manager_1401567E0*>(g_0000000141EF6910)->Send(&tEvent);
    }
    Manager_1401567E0* pManager = reinterpret_cast<Manager_1401567E0*>(g_0000000141EF6910);
    if (bWasOpen != bOpen)
        sub_000000014065CCD0(pManager->p0D0, false);
    return true;
}

// Whether the first slot of the lazily built table is free and the interface accepts input.
static __forceinline bool IsReady_1401567E0()
{
    static Initializer_1401567E0 s_tInit;
    return *(int*)g_0000000141F8A0E0 == 0 && g_0000000141EF6910 && reinterpret_cast<Manager_1401567E0*>(g_0000000141EF6910)->bD9;
}

// Opens panel 10 and steps its setting to the next of three values.
// 0x00000001401567E0
void sub_00000001401567E0()
{
    if (g_0000000141EBE4B7)
    {
        if (!IsReady_1401567E0())
            return;
        if (!sub_00000001400A03E0(10))
            SetPanel_1401567E0(10, PANEL_OPEN, true);
        switch (sub_0000000140823E40(sub_00000001400A85E0()))
        {
        case 0:
        {
            Object_140824160* pSetting = reinterpret_cast<Object_140824160*>(sub_00000001400A85E0());
            sub_0000000140824160(pSetting, 1);
            break;
        }
        case 1:
        {
            Object_140824160* pSetting = reinterpret_cast<Object_140824160*>(sub_00000001400A85E0());
            sub_0000000140824160(pSetting, 2);
            break;
        }
        case 2:
        {
            Object_140824160* pSetting = reinterpret_cast<Object_140824160*>(sub_00000001400A85E0());
            sub_0000000140824160(pSetting, 0);
            break;
        }
        }
    }
    else
        g_0000000141ECE430 = Pair_141ECE430{0, 0};
}
