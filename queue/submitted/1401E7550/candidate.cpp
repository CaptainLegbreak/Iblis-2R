struct Unit
{
    int type;                       // 0x00
    int classId;                    // 0x04
};

extern int g_PlayerIndex;   // 0x0000000141EBE5EC
Unit* sub_0000000140073B10(int);   // 0x0000000140073B10
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
struct UnitRef_1401E7550
{
    int nUnitId;                    // 0x00
    int nPad;                       // 0x04
};

bool sub_000000014017FBC0(UnitRef_1401E7550* pRef);   // 0x000000014017FBC0
void* sub_0000000140180070();   // 0x0000000140180070
bool sub_0000000140082F30();   // 0x0000000140082F30
int sub_0000000140274E90(int nUnused, Unit* pPlayer, int nClassId, int nFlag, void* pContext, void* pExtra);   // 0x0000000140274E90

// Resolves a unit id to a type-1 unit and hands its class id to sub_140274E90 for the local player.
// 0x00000001401E7550
int sub_00000001401E7550(UnitRef_1401E7550 tRef)
{
    if (!sub_000000014017FBC0(&tRef))
        return 0;
    Unit* pUnit = sub_000000014006DD30(tRef.nUnitId, 1);
    if (!pUnit)
        return 0;
    void* pContext = sub_0000000140180070();
    int nFlag = sub_0000000140082F30();
    int nClassId = pUnit->classId;
    Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    return sub_0000000140274E90(0, pPlayer, nClassId, nFlag, pContext, nullptr);
}
