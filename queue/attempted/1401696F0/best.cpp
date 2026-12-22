// When forced or flag 0x1E is set: finds the unit the player's link points at (type 7 links owned by the player
// with state 0), looks up that unit and hands it to 0x14026E900 and 0x1401697D0.
struct Unit { int type; int classId; int id; };
struct sub_0000000140CEDC90_Link
{
    char _unk0x00[0x4];
    int nType;
    unsigned int dwUnitId;
    unsigned int dwOwnerId;
    char _unk0x10[0x10];
    int nState;
    char _unk0x24[0xC];
    sub_0000000140CEDC90_Link* pNext;
};
bool sub_00000001400A03E0(int nValue);   // 0x00000001400A03E0
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern sub_0000000140CEDC90_Link* g_0000000141ED9CA8;   // 0x0000000141ED9CA8
int sub_000000014026E900(void* pContext, Unit* pUnit, void* p3, void* p4, void* p5, void* p6, int n7);   // 0x000000014026E900
bool sub_00000001401697D0(Unit* pUnit, void* pContext);   // 0x00000001401697D0

// The unit the player's first open type 7 link points at, or the lookup of -1.
static __forceinline Unit* LinkedUnit_1401696F0()
{
    Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    if (pPlayer)
    {
        sub_0000000140CEDC90_Link* pLink = g_0000000141ED9CA8;
        unsigned int nPlayerId = pPlayer->id;
        for (; pLink; pLink = pLink->pNext)
        {
            if (pLink->nType == 7 && pLink->dwOwnerId == nPlayerId && pLink->nState == 0)
                return sub_000000014006DD30(pLink->dwUnitId, 1);
        }
    }
    return sub_000000014006DD30(-1, 1);
}

// Hands the player's linked unit to 0x14026E900 and 0x1401697D0.
static __forceinline bool UseLinkedUnit_1401696F0(void* pContext)
{
    Unit* pUnit = LinkedUnit_1401696F0();
    if (!pUnit || !pContext)
        return false;
    if (!sub_000000014026E900(pContext, pUnit, nullptr, nullptr, nullptr, nullptr, 0))
        return false;
    if (!sub_00000001401697D0(pUnit, pContext))
        return false;
    return true;
}

// 0x00000001401696F0
bool sub_00000001401696F0(void* pContext, bool bForce)
{
    if (!bForce && !sub_00000001400A03E0(0x1E))
        return false;
    return UseLinkedUnit_1401696F0(pContext);
}
