// When forced or flag 0x1E is set: finds the unit the player's link points at (type 7 links owned by the player
// with state 0), looks up that unit and hands it to 0x140227A70 and 0x14013B3D0.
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
bool sub_00000001400A03E0(int nValue);   // 0x00000001400A03E0
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
Unit* sub_0000000140067470(int nUnitId, int nUnitType);   // 0x0000000140067470
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern sub_0000000140C6D100_Link* g_0000000141DEAAD0;   // 0x0000000141DEAAD0
int sub_0000000140227A70(void* pContext, Unit* pUnit, void* p3, void* p4, void* p5, void* p6, int n7);   // 0x0000000140227A70
bool sub_000000014013B3D0(Unit* pUnit, void* pContext);   // 0x000000014013B3D0

// The unit the player's first open type 7 link points at, or the lookup of -1.
static __forceinline Unit* LinkedUnit_14013B2F0()
{
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (pPlayer)
    {
        sub_0000000140C6D100_Link* pLink = g_0000000141DEAAD0;
        unsigned int nPlayerId = pPlayer->id;
        for (; pLink; pLink = pLink->pNext)
        {
            if (pLink->nType == 7 && pLink->dwOwnerId == nPlayerId && pLink->nState == 0)
                return sub_0000000140067470(pLink->dwUnitId, 1);
        }
    }
    return sub_0000000140067470(-1, 1);
}

// Hands the player's linked unit to 0x140227A70 and 0x14013B3D0.
static __forceinline bool UseLinkedUnit_14013B2F0(void* pContext)
{
    Unit* pUnit = LinkedUnit_14013B2F0();
    if (!pUnit || !pContext)
        return false;
    if (!sub_0000000140227A70(pContext, pUnit, nullptr, nullptr, nullptr, nullptr, 0))
        return false;
    if (!sub_000000014013B3D0(pUnit, pContext))
        return false;
    return true;
}

// 0x000000014013B2F0
bool sub_000000014013B2F0(void* pContext, bool bForce)
{
    if (!bForce && !sub_00000001400A03E0(0x1E))
        return false;
    return UseLinkedUnit_14013B2F0(pContext);
}
