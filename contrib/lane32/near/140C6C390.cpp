unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

static __forceinline unsigned long long HashName_140C6C390(const char* szName)
{
    return sub_000000014005FAB0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Heap_140C6C390
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_140C6C390
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData;
    bool bEnabled;

    Event_140C6C390(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
        bEnabled = true;
        pData = nullptr;
    }

    ~Event_140C6C390()
    {
        if (pData)
            reinterpret_cast<Heap_140C6C390*>(&g_0000000141998D18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0

struct Manager_140C6C390
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140C6C390* pEvent);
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

struct Unit_140C6C390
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
    __forceinline bool Is(int n) const { return this && n5C == n; }
    __forceinline int Not(int n) const { return this ? n5C != n : 1; }
    __forceinline unsigned char Mode() const { return n5C; }
    __forceinline bool Is1() const { return n5C == 1; }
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
inline Event_140C6C390 MakePanelEvent(bool bOpen)
{
    if (bOpen)
        return Event_140C6C390(HashName_140C6C390("PanelManager"), HashName_140C6C390("OpenPanel"));
    return Event_140C6C390(HashName_140C6C390("PanelManager"), HashName_140C6C390("ClosePanel"));
}

// Opens, closes or toggles a panel, remembers its state while the player is alive, and tells the panel manager.
static __forceinline bool SetPanel_140C6C390(int nPanel, int nMode, bool bNotify)
{
    const bool bWasOpen = g_0000000141DDF000[nPanel];
    if (g_0000000141D22448 && g_0000000141D22448->n5C == 1 && (nPanel == 0x1D || nPanel == 0x1E))
        return false;
    if (!sub_000000014008FC90(nPanel, nMode, true))
        return false;
    Unit_140C6C390* pPlayer = reinterpret_cast<Unit_140C6C390*>(sub_000000014006B290(g_PlayerIndex));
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
        Event_140C6C390 tEvent = MakePanelEvent(bOpen);
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), szName, strlen(szName) + 1);
        tEvent.bEnabled = true;
        if (g_0000000141E076A8)
            reinterpret_cast<Manager_140C6C390*>(g_0000000141E076A8)->Send(&tEvent);
    }
    Manager_140C6C390* pManager = reinterpret_cast<Manager_140C6C390*>(g_0000000141E076A8);
    if (bWasOpen != bOpen)
        sub_00000001405ED370(pManager->p0D0, false);
    return true;
}

struct EnumType_0000000140122310;
struct Widget;
struct Widget_140C6C390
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
    virtual EnumType_0000000140122310* GetType();   // slot 11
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
    Widget_140C6C390** ppChildren;                 // 0x058
    unsigned long long nChildren;           // 0x060
};
static __forceinline void ForChildren_140C6C390(Widget_140C6C390* pWidget)
{
    Widget_140C6C390** ppEnd = pWidget->ppChildren + pWidget->nChildren;
    for (Widget_140C6C390** ppChild = pWidget->ppChildren; ppChild != ppEnd; ++ppChild)
    {
        if ((*ppChild)->b50)
            (*ppChild)->V02();
    }
}
struct D2UnitStrc;
D2UnitStrc* sub_0000000140C6D100();   // 0x0000000140C6D100
struct StatList;
struct StatRecord;
int sub_000000014020BB70(StatList* pStatList, int nKey, StatRecord* pRecord);   // 0x000000014020BB70
struct Record_1400DD5D0;
Record_1400DD5D0* sub_00000001400DD5D0(unsigned char nVersion, int nId);   // 0x00000001400DD5D0
struct Record_14026DD20;
Record_14026DD20* sub_000000014026DD20(unsigned char nType, int bAlt, int nId, int nLevel);   // 0x000000014026DD20
struct Hireling_140C6C390 { char unk0x00[6]; unsigned short nId; };
// What the client keeps for an owned unit.
struct OwnerRecord_1400F5790
{
    char unk0x00[0x24];
    Hireling_140C6C390 tHireling;           // 0x24
};
OwnerRecord_1400F5790* sub_00000001400F5790(int nUnitId);   // 0x00000001400F5790
void sub_0000000140C6F630(Widget_140C6C390* pThis, Record_14026DD20* pRecord, int nLevel);   // 0x0000000140C6F630
void sub_0000000140C6D170(Widget_140C6C390* pThis, D2UnitStrc* pUnit, Record_14026DD20* pRecord);   // 0x0000000140C6D170
void sub_0000000140C6CF70();   // 0x0000000140C6CF70
struct UnitView_140C6C390
{
    char unk0x000[0x08];
    int nId;                                // 0x008
    char unk0x00C[0x88 - 0x0C];
    StatList* pStats;                       // 0x088
    char unk0x090[0x1BD - 0x90];
    unsigned char nVersion;                 // 0x1BD
};

static Hireling_140C6C390* Same(Hireling_140C6C390* const& p) { return p; }
static __forceinline Hireling_140C6C390* GetHireling_140C6C390(int nUnitId)
{
    OwnerRecord_1400F5790* pOwned = sub_00000001400F5790(nUnitId);
    Hireling_140C6C390* p = &pOwned->tHireling; if (!pOwned) p = nullptr; for (int nOnce = 1; nOnce; --nOnce) { } return p;
}
static __forceinline int GetStat_140C6C390(const UnitView_140C6C390* pUnit, unsigned char nVersion, int nStat)
{
    StatList* pStats = pUnit->pStats;
    if (!pStats)
        return 0;
    Record_1400DD5D0* pRecord = sub_00000001400DD5D0(nVersion, nStat);
    if (!pRecord)
        return 0;
    return sub_000000014020BB70(pStats, nStat << 16, reinterpret_cast<StatRecord*>(pRecord));
}

static __forceinline Settings_077F30* Get() { return g_0000000141D22448; }
static __forceinline int NotR(Settings_077F30* const& p) { return p ? p->n5C != 1 : 1; }
static __forceinline int NotP(Settings_077F30** pp) { Settings_077F30* p = *pp; return p ? p->n5C != 1 : 1; }
struct Holder { Settings_077F30* p; __forceinline Settings_077F30* operator->() const { return p; } __forceinline operator bool() const { return p != nullptr; } };
static __forceinline bool Loc() { Settings_077F30* p = g_0000000141D22448; if (p == nullptr) return false; return p->n5C == 1; }
// Shows the local player's hireling, or closes panel 0x1E without one.
// 0x0000000140C6C390
void sub_0000000140C6C390(Widget_140C6C390* pThis)
{
    D2UnitStrc* pUnit = sub_0000000140C6D100();
    if (pUnit)
    {
        const UnitView_140C6C390* pView = reinterpret_cast<const UnitView_140C6C390*>(pUnit);
        Record_14026DD20* pRecord = nullptr;
        const unsigned char nVersion = pView->nVersion;
        Hireling_140C6C390* pHireling = GetHireling_140C6C390(pView->nId);
        if (pHireling)
        {
            const int nLevel = GetStat_140C6C390(pView, nVersion, 12);
            const int nHireling = pHireling->nId;
            int bAlt;
            if (g_0000000141D22448)
                bAlt = g_0000000141D22448->n5C != 1;
            else
                bAlt = 1;
            pRecord = sub_000000014026DD20(nVersion, bAlt, nHireling, nLevel);
            if (pRecord)
                sub_0000000140C6F630(pThis, pRecord, nLevel);
        }
        sub_0000000140C6D170(pThis, pUnit, pRecord);
        if (g_0000000141DCF25F)
            sub_0000000140C6CF70();
        if (pThis->b50)
            ForChildren_140C6C390(pThis);
    }
    else
        SetPanel_140C6C390(0x1E, PANEL_CLOSE, false);
}
