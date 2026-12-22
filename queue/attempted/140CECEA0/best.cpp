unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

static __forceinline unsigned long long HashName_140CECEA0(const char* szName)
{
    return sub_00000001400649B0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Heap_140CECEA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern char g_0000000141A87F18[];   // 0x0000000141A87F18

struct Event_140CECEA0
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    Event_140CECEA0(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~Event_140CECEA0()
    {
        if (pData)
            reinterpret_cast<Heap_140CECEA0*>(g_0000000141A87F18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0

struct Manager_140CECEA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140CECEA0* pEvent);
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

struct Unit_140CECEA0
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
    __forceinline bool Is(int n) const { return this && n5C == n; }
    __forceinline int Not(int n) const { return this ? n5C != n : 1; }
    __forceinline unsigned char Mode() const { return n5C; }
    __forceinline bool Is1() const { return n5C == 1; }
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
static __forceinline bool SetPanel_140CECEA0(int nPanel, int nMode, bool bNotify)
{
    const bool bWasOpen = sub_00000001400A03E0(nPanel);
    if (g_0000000141E11688 && g_0000000141E11688->n5C == 1 && (nPanel == 0x1D || nPanel == 0x1E))
        return false;
    if (!sub_00000001400A0460(nPanel, nMode, true))
        return false;
    Unit_140CECEA0* pPlayer = reinterpret_cast<Unit_140CECEA0*>(sub_0000000140073B10(g_PlayerIndex));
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
        const unsigned long long nTarget = HashName_140CECEA0("PanelManager");
        Event_140CECEA0 tEvent(nTarget, nAction);
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), szName, strlen(szName) + 1);
        tEvent.bEnabled = true;
        if (g_0000000141EF6910)
            reinterpret_cast<Manager_140CECEA0*>(g_0000000141EF6910)->Send(&tEvent);
    }
    Manager_140CECEA0* pManager = reinterpret_cast<Manager_140CECEA0*>(g_0000000141EF6910);
    if (bWasOpen != bOpen)
        sub_000000014065CCD0(pManager->p0D0, false);
    return true;
}

struct EnumType_000000014014D5A0;
struct Widget;
struct Widget_140CECEA0
{
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09(bool bValue);
    virtual void V10(bool bValue);
    virtual EnumType_000000014014D5A0* GetType();   // slot 11
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    char unk0x008[0x50 - 0x08];
    bool b50;                               // 0x050
    bool bVisible;                          // 0x051
    char unk0x052[0x58 - 0x52];
    Widget_140CECEA0** ppChildren;                 // 0x058
    unsigned long long nChildren;           // 0x060
};
static __forceinline void ForChildren_140CECEA0(Widget_140CECEA0* pWidget)
{
    Widget_140CECEA0** ppEnd = pWidget->ppChildren + pWidget->nChildren;
    for (Widget_140CECEA0** ppChild = pWidget->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->b50)
            (*ppChild)->V02();
    }
}
struct D2UnitStrc;
D2UnitStrc* sub_0000000140CEDC90();   // 0x0000000140CEDC90
struct StatList;
struct StatRecord;
int sub_0000000140250F10(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x0000000140250F10
struct Record_1400F94C0;
Record_1400F94C0* sub_00000001400F94C0(unsigned char nVersion, int nId);   // 0x00000001400F94C0
struct Record_1402B5AA0;
Record_1402B5AA0* sub_00000001402B5AA0(unsigned char nType, int bAlt, int nId, int nLevel);   // 0x00000001402B5AA0
struct Hireling_140CECEA0 { char unk0x00[6]; unsigned short nId; };
Hireling_140CECEA0* sub_0000000140115DC0(int nUnitId);   // 0x0000000140115DC0
void sub_0000000140CF0170(Widget_140CECEA0* pThis, Record_1402B5AA0* pRecord, int nLevel);   // 0x0000000140CF0170
void sub_0000000140CEDCF0(Widget_140CECEA0* pThis, D2UnitStrc* pUnit, Record_1402B5AA0* pRecord);   // 0x0000000140CEDCF0
void sub_0000000140CEDB00();   // 0x0000000140CEDB00
struct UnitView_140CECEA0
{
    char unk0x000[0x08];
    int nId;                                // 0x008
    char unk0x00C[0x88 - 0x0C];
    StatList* pStats;                       // 0x088
    char unk0x090[0x1BD - 0x90];
    unsigned char nVersion;                 // 0x1BD
};

static __forceinline int GetStat_140CECEA0(const UnitView_140CECEA0* pUnit, int nStat)
{
    StatList* pStats = pUnit->pStats;
    if (!pStats)
        return 0;
    Record_1400F94C0* pRecord = sub_00000001400F94C0(pUnit->nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_0000000140250F10(pStats, nStat << 16, reinterpret_cast<StatRecord*>(pRecord));
}

static __forceinline Settings_077F30* Get() { return g_0000000141E11688; }
static __forceinline int NotR(Settings_077F30* const& p) { return p ? p->n5C != 1 : 1; }
static __forceinline int NotP(Settings_077F30** pp) { Settings_077F30* p = *pp; return p ? p->n5C != 1 : 1; }
struct Holder { Settings_077F30* p; __forceinline Settings_077F30* operator->() const { return p; } __forceinline operator bool() const { return p != nullptr; } };
static __forceinline bool Loc() { Settings_077F30* p = g_0000000141E11688; if (p == nullptr) return false; return p->n5C == 1; }
// Shows the local player's hireling, or closes panel 0x1E without one.
// 0x0000000140CECEA0
void sub_0000000140CECEA0(Widget_140CECEA0* pThis)
{
    D2UnitStrc* pUnit = sub_0000000140CEDC90();
    if (pUnit)
    {
        const UnitView_140CECEA0* pView = reinterpret_cast<const UnitView_140CECEA0*>(pUnit);
        Record_1402B5AA0* pRecord = nullptr;
        const unsigned char nVersion = pView->nVersion;
        Hireling_140CECEA0* pHireling = sub_0000000140115DC0(pView->nId);
        if (pHireling)
        {
            const int nLevel = GetStat_140CECEA0(pView, 12);
            const int nHireling = pHireling->nId;
            int bAlt;
            if (g_0000000141E11688)
                bAlt = g_0000000141E11688->n5C != 1;
            else
                bAlt = 1;
            pRecord = sub_00000001402B5AA0(nVersion, bAlt, nHireling, nLevel);
            if (pRecord)
                sub_0000000140CF0170(pThis, pRecord, nLevel);
        }
        sub_0000000140CEDCF0(pThis, pUnit, pRecord);
        if (g_0000000141EBE4B7)
            sub_0000000140CEDB00();
        if (pThis->b50)
            ForChildren_140CECEA0(pThis);
    }
    else
        SetPanel_140CECEA0(0x1E, PANEL_CLOSE, false);
}
