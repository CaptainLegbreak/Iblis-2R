struct Unit;

extern int g_PlayerIndex;   // 0x0000000141EBE5EC

Unit* sub_0000000140073B10(int); // 0x140073B10
int sub_000000014027CFE0(Unit* pUnit, void* pTarget, int* pOut);   // 0x000000014027CFE0
int sub_000000014028A080(Unit* pUnit, int nValue, void* pTarget, int nArg4, int nArg5);   // 0x000000014028A080
bool sub_00000001400A03E0(int nId);   // 0x00000001400A03E0

// 0x00000001401680F0
bool sub_00000001401680F0(void* pTarget)
{
    Unit* pUnit = sub_0000000140073B10(g_PlayerIndex);
    int nValue;
    if (sub_000000014027CFE0(pUnit, pTarget, &nValue) && sub_000000014028A080(pUnit, nValue, pTarget, 1, 0) && !sub_00000001400A03E0(0x16))
        return true;
    return false;
}
