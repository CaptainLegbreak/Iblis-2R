unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

static __forceinline unsigned long long HashName_14012C6F0(const char* szName)
{
    return sub_000000014005FAB0(szName + 1, (0xcbf29ce484222325ull ^ (unsigned char)*szName) * 0x100000001b3ull);
}

#include <intrin.h>
extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct Heap_14012C6F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

struct Event_14012C6F0
{
    unsigned long long nTarget;
    unsigned long long nAction;
    void* pData;
    bool bEnabled;

    Event_14012C6F0(unsigned long long nTargetName, unsigned long long nActionName)
    {
        nTarget = nTargetName;
        nAction = nActionName;
        bEnabled = true;
        pData = nullptr;
    }

    ~Event_14012C6F0()
    {
        if (pData)
            reinterpret_cast<Heap_14012C6F0*>((char*)&g_0000000141998D18)->Free(pData);
    }
};

// The verified unit takes the buffer; the event keeps it at the same place.
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0

struct Manager_14012C6F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_14012C6F0* pEvent);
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

struct Unit_14012C6F0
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
inline Event_14012C6F0 MakePanelEvent(bool bOpen)
{
    if (bOpen)
        return Event_14012C6F0(HashName_14012C6F0("PanelManager"), HashName_14012C6F0("OpenPanel"));
    return Event_14012C6F0(HashName_14012C6F0("PanelManager"), HashName_14012C6F0("ClosePanel"));
}

// Opens, closes or toggles a panel, remembers its state while the player is alive, and tells the panel manager.
static __forceinline bool SetPanel_14012C6F0(int nPanel, int nMode, bool bNotify)
{
    const bool bWasOpen = IsFeatureEnabled(nPanel);
    if (!sub_000000014008FC90(nPanel, nMode, true))
        return false;
    Unit_14012C6F0* pPlayer = reinterpret_cast<Unit_14012C6F0*>(sub_000000014006B290(g_PlayerIndex));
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
        Event_14012C6F0 tEvent = MakePanelEvent(bOpen);
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tEvent), szName, strlen(szName) + 1);
        tEvent.bEnabled = true;
        if (g_0000000141E076A8)
            reinterpret_cast<Manager_14012C6F0*>(g_0000000141E076A8)->Send(&tEvent);
    }
    Manager_14012C6F0* pManager = reinterpret_cast<Manager_14012C6F0*>(g_0000000141E076A8);
    if (bWasOpen != bOpen)
        sub_00000001405ED370(pManager->p0D0, false);
    return true;
}

struct Inventory_14012C6F0
{
    int nSignature;                         // 0x00
};
struct ItemLink_14012C6F0
{
    char pad000[0x40];
    struct Unit* pItem;                     // 0x40
};
struct Found_14012C6F0
{
    char pad000[0x18];
    ItemLink_14012C6F0* pLink;              // 0x18
};
struct D2UnitStrc;
void* sub_0000000140236970(D2UnitStrc* pUnit);   // 0x0000000140236970
struct GridInfo;
extern GridInfo g_GridInfo;   // 0x00000001418A6950
struct Grid;
struct Inventory;
struct Info;
Grid* INVENTORY_GetGrid(Inventory* pInventory, unsigned long long nGrid, const Info* pInfo);   // 0x000000014023E110
int ITEMSIsA(void* pUnit, int nType);   // 0x000000014022CD00

// Toggles panel 0x1A when the player carries an item of type 0x13 there.
// 0x000000014012C6F0
void sub_000000014012C6F0()
{
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (!pPlayer)
        return;
    Inventory_14012C6F0* pInventory = (Inventory_14012C6F0*)sub_0000000140236970(reinterpret_cast<D2UnitStrc*>(pPlayer));
    if (!pInventory || pInventory->nSignature != 0x1020304)
        return;
    Found_14012C6F0* pFound = (Found_14012C6F0*)INVENTORY_GetGrid(reinterpret_cast<Inventory*>(pInventory), 0, reinterpret_cast<const Info*>(&g_GridInfo));
    if (!pFound)
        return;
    Unit* pItem = pFound->pLink->pItem;
    if (!pItem || !ITEMSIsA(pItem, 0x13))
        return;
    SetPanel_14012C6F0(0x1A, PANEL_TOGGLE, true);
}
