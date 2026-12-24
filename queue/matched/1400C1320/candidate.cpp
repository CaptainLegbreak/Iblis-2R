struct Unit;
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern char g_0000000141C38C48;   // 0x0000000141C38C48
void* sub_00000001400D3870(void* pArg);   // 0x00000001400D3870
Unit* sub_000000014006B290(int);   // 0x000000014006B290
int sub_0000000140125140(int nArg);   // 0x0000000140125140
int sub_00000001400D4EB0(void* pArg, Unit* pUnit, void* pContext);   // 0x00000001400D4EB0

// 0x00000001400C1320
bool sub_00000001400C1320(void* pArg, int nUnitId, int nFlags)
{
    if (!g_0000000141DCF25F || !g_0000000141C38C48 || nFlags)
    {
        return false;
    }
    void* pContext = sub_00000001400D3870(pArg);
    if (!pContext)
    {
        return false;
    }
    Unit* pUnit = sub_000000014006B290(nUnitId);
    int nValue = sub_0000000140125140(0);
    // 0x1400D4EB0 never reads its first argument (LTCG dropped it), so nothing is passed there.
    if (sub_00000001400D4EB0(nullptr, pUnit, pContext) == 3 && nValue == 0x172)
    {
        return false;
    }
    return true;
}
