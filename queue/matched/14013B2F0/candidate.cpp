// When forced or flag 0x1E is set: finds the unit the player's link points at (type 7 links owned by the player
// with state 0), looks up that unit and hands it to 0x140227A70 and 0x14013B3D0.
struct Context_14013B2F0 { void* p; };
struct Unit { int type; int classId; int id; };
struct sub_0000000140C6D100_Link
{
    char _unk0x00[0x4];
    int nType;
    unsigned int dwUnitId;
    unsigned int dwOwnerId;
    char _unk0x10[0x10];
    int nState;
    char _unk0x24[0xC];
    sub_0000000140C6D100_Link* pNext;
};
extern bool g_0000000141DDF000[];   // 0x0000000141DDF000
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
struct UnitHashTable_140067470
{
    void* apFirst[128];                     // by the low seven bits of the id
};
extern UnitHashTable_140067470 g_0000000141DCF310[];   // 0x0000000141DCF310
Unit* sub_0000000140067470(UnitHashTable_140067470* pTable, unsigned int nBucket, int nUnitId, int nUnitType);   // 0x0000000140067470
// iblis: differs the image passes the table and the bucket as well (see any call); the other declaration is 95032's
static inline Unit* GetUnit_140067470(int nUnitId, int nUnitType)
{
    return sub_0000000140067470(&g_0000000141DCF310[nUnitType], nUnitId & 0x7F, nUnitId, nUnitType);
}
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern sub_0000000140C6D100_Link* g_0000000141DEAAD0;   // 0x0000000141DEAAD0
int sub_0000000140227A70(Unit* pContext, Unit* pUnit, void* p3, void* p4, void* p5, void* p6, int n7);   // 0x0000000140227A70
bool sub_000000014013B3D0(Unit* pUnit, void* pContext);   // 0x000000014013B3D0

// The first open type 7 link of an owner.
static __forceinline sub_0000000140C6D100_Link* FindLink_14013B2F0(Unit* pOwner)
{
    sub_0000000140C6D100_Link* pLink = g_0000000141DEAAD0;
    const unsigned int nOwnerId = pOwner->id;
    for (; pLink; pLink = pLink->pNext)
    {
        if (pLink->nType == 7 && pLink->dwOwnerId == nOwnerId && pLink->nState == 0)
            return pLink;
    }
    return nullptr;
}
// The id of the unit it points at, or -1.
static __forceinline int LinkedUnitId_14013B2F0()
{
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (!pPlayer)
        return -1;
    sub_0000000140C6D100_Link* pLink = FindLink_14013B2F0(pPlayer);
    return pLink ? pLink->dwUnitId : -1;

}

// Hands the player's linked unit to 0x140227A70 and 0x14013B3D0.
static bool Use_14013B2F0(void* pContext, Unit* pUnit) { return sub_0000000140227A70((Unit*)pContext, pUnit, nullptr, nullptr, nullptr, nullptr, 0) && sub_000000014013B3D0(pUnit, pContext); }
static __forceinline bool UseLinkedUnit_14013B2F0(void* pContext)
{
    struct { Unit* p; } tUnit;   // non-original: a one-member struct decides the register
    tUnit.p = GetUnit_140067470(LinkedUnitId_14013B2F0(), 1);
    return tUnit.p && pContext && Use_14013B2F0(pContext, tUnit.p);

}

// 0x000000014013B2F0
bool sub_000000014013B2F0(void* pContext, bool bForce)
{
    if (!bForce && !g_0000000141DDF000[0x1E])
        return false;
    return UseLinkedUnit_14013B2F0(pContext);

}
