struct Unit;

extern int g_PlayerIndex;   // 0x0000000141DD2314

Unit* sub_000000014006B290(int); // 0x14006B290
int sub_0000000140236280(Unit* pUnit, void* pTarget, int* pOut);   // 0x0000000140236280
int sub_0000000140242F70(Unit* pUnit, int nValue, void* pTarget, int nArg4, int nArg5);   // 0x0000000140242F70
extern bool g_0000000141DDF000[];   // 0x0000000141DDF000
inline bool IsFeatureEnabled(int nId) { return g_0000000141DDF000[nId]; }

// 0x0000000140139C30
bool sub_0000000140139C30(void* pTarget)
{
    Unit* pUnit = sub_000000014006B290(g_PlayerIndex);
    int nValue;
    if (sub_0000000140236280(pUnit, pTarget, &nValue) && sub_0000000140242F70(pUnit, nValue, pTarget, 1, 0) && !IsFeatureEnabled(0x16))
        return true;
    return false;
}
