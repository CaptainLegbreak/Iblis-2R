#include <cstdint>
typedef unsigned char uint8_t;
struct sub_0000000140C6D100_Link
{
    int n00;                                // 0x00
    int nType;                              // 0x04
    unsigned int dwUnitId;                  // 0x08
    unsigned int dwOwnerId;                 // 0x0C
    int nMode;                              // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    int nLife;                              // 0x1C
    char pad20[0x10];
    sub_0000000140C6D100_Link* pNext;       // 0x30
};
struct RosterPet_1400E4A40
{
    unsigned int dwUnitId;                  // 0x00
    RosterPet_1400E4A40* pNext;             // 0x08
};
struct Unit_00000001400E7DA0
{
    char pad000[0x48];
    unsigned int nId;                       // 0x48
    int nValue;                             // 0x4C
    char pad050[0x0C];
    int nMode;                              // 0x5C
    char pad060[0x18];
    RosterPet_1400E4A40* pNodes;            // 0x78
    char pad080[0x148 - 0x80];
    Unit_00000001400E7DA0* pNext;           // 0x148
};
struct Unit;
struct UnitHashTable_140067470;
struct Message
{
    unsigned long long pVtbl;               // 0x00
    unsigned long long action;              // 0x08
    void* data;                             // 0x10
    bool flag;                              // 0x18
};
struct UI
{
    void** table;                           // 0x00
};
struct IAllocator_0000000141527E90;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern Unit_00000001400E7DA0* g_0000000141DE5628;   // 0x0000000141DE5628
extern UnitHashTable_140067470 g_0000000141DCF710;   // 0x0000000141DCF710
void sub_00000001400D14A0();   // 0x00000001400D14A0
unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
extern sub_0000000140C6D100_Link* g_0000000141DEAAD0;   // 0x0000000141DEAAD0
// The verified search, kept in the unit so that the compiler sees which registers it leaves alone, as the original's whole-program build did.
// 0x00000001400F5790
static __declspec(noinline) sub_0000000140C6D100_Link* sub_00000001400F5790(unsigned int dwUnitId)
{
    for (sub_0000000140C6D100_Link* pLink = g_0000000141DEAAD0; pLink; pLink = pLink->pNext)
    {
        if (pLink->dwUnitId == dwUnitId)
            return pLink;
    }
    return nullptr;
}
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs this unit declares it on its own view of the same types
int STATLIST_GetMaxLifeFromUnit(Unit* pUnit);   // 0x000000014020FA50
void STATLIST_SetUnitStat(Unit* p, int stat, int value, unsigned short layer);   // 0x000000014020E5D0

static __forceinline int ROSTER_HasPet(const Unit_00000001400E7DA0* pEntry, unsigned int dwUnitId)
{
    for (RosterPet_1400E4A40* pPet = pEntry->pNodes; pPet; pPet = pPet->pNext)
    {
        if (pPet->dwUnitId == dwUnitId)
            return 1;
    }
    return 0;
}
static __forceinline Unit_00000001400E7DA0* ROSTER_Find(unsigned int dwUnitId)
{
    Unit_00000001400E7DA0* pEntry = g_0000000141DE5628;
    if (dwUnitId == -1)
        return nullptr;
    for (; pEntry; pEntry = pEntry->pNext)
    {
        if (pEntry->nId == dwUnitId || ROSTER_HasPet(pEntry, dwUnitId))
            return pEntry;
    }
    return nullptr;
}
inline unsigned long long HashName(const char* pName)
{
    return sub_000000014005FAB0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}
static __forceinline void SendMessage_1400E4A40()
{
    auto target = HashName("PartyPanelMessage");
    auto action = HashName("RebuildList");
    Message m;
    m.data = nullptr;
    m.flag = true;
    m.pVtbl = target;
    m.action = action;
    UI* const pUI = g_0000000141E076A8;
    if (pUI)
    {
        using Dispatch = void (*)(UI*, Message*);
        reinterpret_cast<Dispatch>(pUI->table[4])(pUI, &m);
        if (m.data)
        {
            using Free = void (*)(void*, void*);
            void*** const ppAllocator = reinterpret_cast<void***>(&reinterpret_cast<char&>(g_0000000141998D18));
            reinterpret_cast<Free>((*ppAllocator)[4])(ppAllocator, m.data);
        }
    }
}
static __forceinline void ROSTER_SetLife(unsigned int dwUnitId, int nLife, unsigned short nMode)
{
    Unit_00000001400E7DA0* const pEntry = ROSTER_Find(dwUnitId);
    if (!pEntry)
        return;
    pEntry->nValue = nLife;
    pEntry->nMode = nMode;
    sub_00000001400D14A0();
    SendMessage_1400E4A40();
}
static __forceinline Unit* CUNIT_GetClientUnit(int nUnitId)
{
    return sub_0000000140067470(&g_0000000141DCF710, nUnitId & 0x7F, nUnitId, 1);
}
static __forceinline void ROSTERPET_SetLife(unsigned int dwUnitId, int nLife, unsigned short nMode)
{
    sub_0000000140C6D100_Link* const pLink = sub_00000001400F5790(dwUnitId);
    if (!pLink)
        return;
    pLink->nLife = nLife;
    pLink->nMode = nMode;
    if (pLink->nType != 7)
        return;
    Unit* const pUnit = CUNIT_GetClientUnit(dwUnitId);
    if (pUnit)
        STATLIST_SetUnitStat(pUnit, 6, STATLIST_GetMaxLifeFromUnit(pUnit) * nLife / 100, 0);
}
#pragma pack(push, 1)
struct Packet_1400E4A40
{
    unsigned char nId;                      // 0x00
    unsigned char nUnitType;                // 0x01
    unsigned short nLife;                   // 0x02
    unsigned int dwUnitId;                  // 0x04
    unsigned short nMode;                   // 0x08
};
#pragma pack(pop)

// The packet with the life of a party member, or of a pet when its type byte is 0.
// 0x00000001400E4A40
void sub_00000001400E4A40(const Packet_1400E4A40* pPacket)
{
    const unsigned int dwUnitId = pPacket->dwUnitId;
    const unsigned short nLife = pPacket->nLife;
    const unsigned short nMode = pPacket->nMode;
    if (pPacket->nUnitType)
        ROSTER_SetLife(dwUnitId, nLife, nMode);
    else
        ROSTERPET_SetLife(dwUnitId, nLife, nMode);
}
