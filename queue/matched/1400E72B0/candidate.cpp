extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();
struct D2UnitStrc;
D2UnitStrc* sub_0000000140073B10(int);   // 0x0000000140073B10
int UNITS_GetDistanceToOtherUnit(D2UnitStrc* pUnit1, D2UnitStrc* pUnit2);   // 0x00000001402CADB0
void sub_000000014006EEE0(int, int);   // 0x000000014006EEE0
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

// Likely the unit itself: the id at +0x08 matches a unit id, and UNITS_GetDistanceToOtherUnit takes it first.
struct Owner_1400E72B0
{
    char pad00[0x08];
    int nId;                                // 0x08
    char pad0C[0x138 - 0x0C];
    unsigned long long nLastTick;           // 0x138
};

// Once a second, checks the player's progress; over 25 it reports the owner with code 2 and fails.
// 0x00000001400E72B0
bool sub_00000001400E72B0(Owner_1400E72B0* pThis)
{
    unsigned long long nNow = GetTickCount64();
    if (pThis->nLastTick)
    {
        if ((long long)(nNow - pThis->nLastTick) <= 1000)
            return true;
        if (UNITS_GetDistanceToOtherUnit((D2UnitStrc*)pThis, (D2UnitStrc*)(sub_0000000140073B10(g_PlayerIndex))) > 25)
        {
            sub_000000014006EEE0(pThis->nId, 2);
            return false;
        }
    }
    pThis->nLastTick = nNow;
    return true;
}
