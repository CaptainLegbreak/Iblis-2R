struct Unit;
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern char g_0000000141D27E58;   // 0x0000000141D27E58
void* sub_00000001400EB290(void* pArg);   // 0x00000001400EB290
Unit* sub_0000000140073B10(int);   // 0x0000000140073B10
int sub_0000000140150290(int nArg);   // 0x0000000140150290
int sub_00000001400EC670(void* pArg, Unit* pUnit, void* pContext);   // 0x00000001400EC670

// 0x00000001400D8B20
bool sub_00000001400D8B20(void* pArg, int nUnitId, int nFlags)
{
    if (!g_0000000141EBE4B7 || !g_0000000141D27E58 || nFlags)
    {
        return false;
    }
    void* pContext = sub_00000001400EB290(pArg);
    if (!pContext)
    {
        return false;
    }
    Unit* pUnit = sub_0000000140073B10(nUnitId);
    int nValue = sub_0000000140150290(0);
    // 0x1400EC670 never reads its first argument (LTCG dropped it), so nothing is passed there.
    if (sub_00000001400EC670(nullptr, pUnit, pContext) == 3 && nValue == 0x172)
    {
        return false;
    }
    return true;
}
