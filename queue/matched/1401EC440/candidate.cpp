unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

static __forceinline unsigned long long HashName_1401EC440(const char* szName)
{
    return sub_00000001400649B0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Heap_1401EC440
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

struct Event_1401EC440
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData = nullptr;
    bool bEnabled = true;

    Event_1401EC440(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
    }

    ~Event_1401EC440()
    {
        if (pData)
            reinterpret_cast<Heap_1401EC440*>((char*)&g_0000000141A87F18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0

struct Manager_1401EC440
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_1401EC440* pEvent);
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

struct Unit_1401EC440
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
static __forceinline bool SetPanel_1401EC440(int nPanel, int nMode, bool bNotify)
{
    const bool bWasOpen = sub_00000001400A03E0(nPanel);
    if (g_0000000141E11688 && g_0000000141E11688->n5C == 1 && (nPanel == 0x1D || nPanel == 0x1E))
        return false;
    if (!sub_00000001400A0460(nPanel, nMode, true))
        return false;
    Unit_1401EC440* pPlayer = reinterpret_cast<Unit_1401EC440*>(sub_0000000140073B10(g_PlayerIndex));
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
        const unsigned long long nTarget = HashName_1401EC440("PanelManager");
        Event_1401EC440 tEvent(nTarget, nAction);
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&tEvent), szName, strlen(szName) + 1);
        tEvent.bEnabled = true;
        if (g_0000000141EF6910)
            reinterpret_cast<Manager_1401EC440*>(g_0000000141EF6910)->Send(&tEvent);
    }
    Manager_1401EC440* pManager = reinterpret_cast<Manager_1401EC440*>(g_0000000141EF6910);
    if (bWasOpen != bOpen)
        sub_000000014065CCD0(pManager->p0D0, false);
    return true;
}

struct D2UnitStrc;
struct ItemData_1401EC440 { char unk0x00[0x55]; unsigned char b55; };
struct UnitView_1401EC440
{
    int nType;                              // 0x000
    unsigned int nClassId;                  // 0x004
    unsigned int nId;                       // 0x008
    int nMode;                              // 0x00C
    ItemData_1401EC440* pItemData;                 // 0x010
    char unk0x018[0x1BD - 0x18];
    unsigned char nVersion;                 // 0x1BD
};
struct SlotFlag_0000000141E12221
{
    unsigned char bActive;
    unsigned char aUnknown[15];
};
extern SlotFlag_0000000141E12221 g_0000000141E12221[];   // 0x0000000141E12221
extern int g_00000001419D4468;   // 0x00000001419D4468
extern int g_00000001419D416C;   // 0x00000001419D416C
extern int g_0000000141EC1650;   // 0x0000000141EC1650
extern int g_0000000141EC1648;   // 0x0000000141EC1648
extern char g_0000000141EBE5C6;   // 0x0000000141EBE5C6
extern char g_0000000141EBE5C7;   // 0x0000000141EBE5C7
extern int g_00000001419E7E74;   // 0x00000001419E7E74
void sub_00000001401073B0(unsigned int nIndex);   // 0x00000001401073B0
struct Record_14025BCE0 { char unk0x00[0x80]; unsigned int dwCode; };
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
void sub_00000001400F8DE0(void* pMap, unsigned long long nKey, bool* pValue);   // 0x00000001400F8DE0
struct D2PathPointStrc { short nX, nY; };
D2PathPointStrc sub_000000014027E790(D2UnitStrc* pUnit);   // 0x000000014027E790
int IsA(void* pItem, int nItemType);   // 0x0000000140273980
struct Group_1402414C0 { char unk0x00[8]; bool b08; };
Group_1402414C0* sub_00000001402414C0(unsigned char nVersion, D2UnitStrc* pItem);   // 0x00000001402414C0
void sub_000000014014AD20(unsigned char nFlag, unsigned int nValue, unsigned char nMode, unsigned int nExtra, D2PathPointStrc nA, unsigned int nB, unsigned int nC, unsigned int nD, unsigned int nE, unsigned int* pIds, unsigned char* pFirst, unsigned char* pSecond);   // 0x000000014014AD20
// iblis: differs the fifth argument is the packed position 0x14027E790 returns

static __forceinline unsigned char GetVersion_1401EC440(const UnitView_1401EC440* pUnit) { if (!pUnit) return 0; return pUnit->nVersion; }
static __forceinline unsigned int GetId_1401EC440(const UnitView_1401EC440* pUnit) { unsigned int nId = -1; if (pUnit) nId = pUnit->nId; return nId; }
static __forceinline unsigned int GetByte55_1401EC440(const UnitView_1401EC440* pUnit)
{
    if (pUnit && pUnit->nType == 4)
    {
        if (!pUnit->pItemData)
            return 0xFF;
        return pUnit->pItemData->b55;
    }
    return 0xFF;
}
static __forceinline bool IsPlainGroup_1401EC440(const UnitView_1401EC440* pItem)
{
    Group_1402414C0* pGroup = sub_00000001402414C0(GetVersion_1401EC440(pItem), reinterpret_cast<D2UnitStrc*>(const_cast<UnitView_1401EC440*>(pItem)));
    return pGroup && !pGroup->b08;
}

// Toggles panel 15 for an item, and reports the item once the panel is open and the option is set.
// 0x00000001401EC440
void sub_00000001401EC440(D2UnitStrc* pUnit)
{
    const UnitView_1401EC440* pItem = reinterpret_cast<const UnitView_1401EC440*>(pUnit);
    g_00000001419D4468 = 0x10;
    g_00000001419D416C = 0x10;
    g_0000000141EC1650 = 0;
    g_0000000141EC1648 = 0;
    g_0000000141EBE5C6 = 0;
    g_0000000141EBE5C7 = 0;
    const unsigned int nPlayer = g_PlayerIndex;
    g_0000000141E12221[nPlayer].bActive = 0;
    sub_00000001401073B0(nPlayer);
    Record_14025BCE0* pRecord = sub_000000014025BCE0(!pItem ? (unsigned char)0 : pItem->nVersion, !pItem ? -1 : pItem->nClassId);
    bool bEnabled = pRecord->dwCode == 0x20646B62;
    sub_00000001400F8DE0(g_0000000141EF6918, 0xB333FDED06D182B4ull, &bEnabled);
    SetPanel_1401EC440(15, PANEL_TOGGLE, false);
    if (sub_00000001400A03E0(15) && bEnabled)
    {
        g_00000001419E7E74 = 1;
        const D2PathPointStrc tPosition = sub_000000014027E790(pUnit);
        const unsigned int nPlayerId = GetId_1401EC440(reinterpret_cast<const UnitView_1401EC440*>(sub_0000000140073B10(g_PlayerIndex)));
        const unsigned int nByte55 = GetByte55_1401EC440(pItem);
        const unsigned int nItemId = GetId_1401EC440(pItem);
        sub_000000014014AD20(IsA(pUnit, 0x12) ? false : IsPlainGroup_1401EC440(pItem), nItemId, 0, nByte55, tPosition, nPlayerId, 0, 0xFF, 0, nullptr, nullptr, nullptr);
    }
}
