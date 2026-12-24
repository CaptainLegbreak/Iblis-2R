unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

static __forceinline unsigned long long HashName_1401A9E70(const char* szName)
{
    return sub_000000014005FAB0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Heap_1401A9E70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_1401A9E70
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    Event_1401A9E70(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~Event_1401A9E70()
    {
        if (pData)
            reinterpret_cast<Heap_1401A9E70*>((char*)&g_0000000141998D18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0

struct Manager_1401A9E70
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_1401A9E70* pEvent);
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

struct Unit_1401A9E70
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
static __forceinline bool SetPanel_1401A9E70(int nPanel, int nMode, bool bNotify)
{
    const bool bWasOpen = sub_00000001400A03E0(nPanel);
    if (g_0000000141D22448 && g_0000000141D22448->n5C == 1 && (nPanel == 0x1D || nPanel == 0x1E))
        return false;
    if (!sub_000000014008FC90(nPanel, nMode, true))
        return false;
    Unit_1401A9E70* pPlayer = reinterpret_cast<Unit_1401A9E70*>(sub_000000014006B290(g_PlayerIndex));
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
        const unsigned long long nTarget = HashName_1401A9E70("PanelManager");
        Event_1401A9E70 tEvent(nTarget, nAction);
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), szName, strlen(szName) + 1);
        tEvent.bEnabled = true;
        if (g_0000000141E076A8)
            reinterpret_cast<Manager_1401A9E70*>(g_0000000141E076A8)->Send(&tEvent);
    }
    Manager_1401A9E70* pManager = reinterpret_cast<Manager_1401A9E70*>(g_0000000141E076A8);
    if (bWasOpen != bOpen)
        sub_00000001405ED370(pManager->p0D0, false);
    return true;
}

struct D2UnitStrc;
struct ItemData_1401A9E70 { char unk0x00[0x55]; unsigned char b55; };
struct UnitView_1401A9E70
{
    int nType;                              // 0x000
    unsigned int nClassId;                  // 0x004
    unsigned int nId;                       // 0x008
    int nMode;                              // 0x00C
    ItemData_1401A9E70* pItemData;                 // 0x010
    char unk0x018[0x1BD - 0x18];
    unsigned char nVersion;                 // 0x1BD
};
struct SlotFlag_0000000141D22FE1
{
    unsigned char bActive;
    unsigned char aUnknown[15];
};
extern SlotFlag_0000000141D22FE1 g_0000000141D22FE1[];   // 0x0000000141D22FE1
extern int g_00000001418E5488;   // 0x00000001418E5488
extern int g_00000001418E518C;   // 0x00000001418E518C
extern int g_0000000141DD2378;   // 0x0000000141DD2378
extern int g_0000000141DD2370;   // 0x0000000141DD2370
extern char g_0000000141DCF2EE;   // 0x0000000141DCF2EE
extern char g_0000000141DCF2EF;   // 0x0000000141DCF2EF
extern int g_00000001418F93A4;   // 0x00000001418F93A4
void sub_00000001400E98D0(unsigned int nIndex);   // 0x00000001400E98D0
struct Record_140214DE0 { char unk0x00[0x80]; unsigned int dwCode; };
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
void sub_00000001400DCEF0(void* pMap, unsigned long long nKey, bool* pValue);   // 0x00000001400DCEF0
struct D2PathPointStrc { short nX, nY; };
D2PathPointStrc sub_0000000140237840(D2UnitStrc* pUnit);   // 0x0000000140237840
int IsA(void* pItem, int nItemType);   // 0x000000014022CD00
struct Group_1401FC170 { char unk0x00[8]; bool b08; };
Group_1401FC170* sub_00000001401FC170(unsigned char nVersion, D2UnitStrc* pItem);   // 0x00000001401FC170
void sub_0000000140121280(unsigned char nFlag, unsigned int nValue, unsigned char nMode, unsigned int nExtra, D2PathPointStrc nA, unsigned int nB, unsigned int nC, unsigned int nD, unsigned int nE, unsigned int* pIds, unsigned char* pFirst, unsigned char* pSecond);   // 0x0000000140121280
// iblis: differs the fifth argument is the packed position 0x140237840 returns

static __forceinline unsigned char GetVersion_1401A9E70(const UnitView_1401A9E70* pUnit) { if (!pUnit) return 0; return pUnit->nVersion; }
static __forceinline unsigned int GetId_1401A9E70(const UnitView_1401A9E70* pUnit) { unsigned int nId = -1; if (pUnit) nId = pUnit->nId; return nId; }
static __forceinline unsigned int GetByte55_1401A9E70(const UnitView_1401A9E70* pUnit)
{
    if (pUnit && pUnit->nType == 4)
    {
        if (!pUnit->pItemData)
            return 0xFF;
        return pUnit->pItemData->b55;
    }
    return 0xFF;
}
static __forceinline bool IsPlainGroup_1401A9E70(const UnitView_1401A9E70* pItem)
{
    Group_1401FC170* pGroup = sub_00000001401FC170(GetVersion_1401A9E70(pItem), reinterpret_cast<D2UnitStrc*>(const_cast<UnitView_1401A9E70*>(pItem)));
    return pGroup && !pGroup->b08;
}

// Toggles panel 15 for an item, and reports the item once the panel is open and the option is set.
// 0x00000001401A9E70
void sub_00000001401A9E70(D2UnitStrc* pUnit)
{
    const UnitView_1401A9E70* pItem = reinterpret_cast<const UnitView_1401A9E70*>(pUnit);
    g_00000001418E5488 = 0x10;
    g_00000001418E518C = 0x10;
    g_0000000141DD2378 = 0;
    g_0000000141DD2370 = 0;
    g_0000000141DCF2EE = 0;
    g_0000000141DCF2EF = 0;
    const unsigned int nPlayer = g_PlayerIndex;
    g_0000000141D22FE1[nPlayer].bActive = 0;
    sub_00000001400E98D0(nPlayer);
    Record_140214DE0* pRecord = sub_0000000140214DE0(!pItem ? (unsigned char)0 : pItem->nVersion, !pItem ? -1 : pItem->nClassId);
    bool bEnabled = pRecord->dwCode == 0x20646B62;
    sub_00000001400DCEF0(g_0000000141E076B0, 0xB333FDED06D182B4ull, &bEnabled);
    SetPanel_1401A9E70(15, PANEL_TOGGLE, false);
    if (sub_00000001400A03E0(15) && bEnabled)
    {
        g_00000001418F93A4 = 1;
        const D2PathPointStrc tPosition = sub_0000000140237840(pUnit);
        const unsigned int nPlayerId = GetId_1401A9E70(reinterpret_cast<const UnitView_1401A9E70*>(sub_000000014006B290(g_PlayerIndex)));
        const unsigned int nByte55 = GetByte55_1401A9E70(pItem);
        const unsigned int nItemId = GetId_1401A9E70(pItem);
        sub_0000000140121280(IsA(pUnit, 0x12) ? false : IsPlainGroup_1401A9E70(pItem), nItemId, 0, nByte55, tPosition, nPlayerId, 0, 0xFF, 0, nullptr, nullptr, nullptr);
    }
}
