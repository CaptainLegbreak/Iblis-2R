// 0x00000001403C1AD0  MONSTERS_GetHirelingResurrectionCost (Iblis-Codex Unknown_006634F0.cpp, 1.14d 0x006637B0)
// D2R reads the multiplier, divisor and cap from the hireling's Hireling.txt row (+0x80/+0x84/+0x88) and keeps
// 1.14d's 15 / 2 / 50000 when there is no row. mxl2012-d2r: "(merc, notClassic, hireling id) -> revive price:
// (level^2 / 2) x 15, capped by hireling columns".
// iblis: std:c++17

struct D2UnitStrc;

struct D2HirelingTxt
{
    char _unk0x00[0x80];
    int nResurrectCostMultiplier;                    // +0x80
    int nResurrectCostDivisor;                       // +0x84
    int nResurrectCostMax;                           // +0x88
};

int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
const D2HirelingTxt* sub_00000001403965D0(unsigned char nDataSet, int bExpansion, int nId, int nLevel);   // 0x00000001403965D0

template <typename T>
inline const T& BlzMax(const T& a, const T& b)
{
    return (a < b) ? b : a;
}

template <typename T>
inline const T& BlzMin(const T& a, const T& b)
{
    return (b < a) ? b : a;
}

// 0x00000001403C1AD0
int MONSTERS_GetHirelingResurrectionCost(D2UnitStrc* pHireling, int bExpansion, int nHirelingId)
{
    const int nLevel = STATLIST_UnitGetStatValue(pHireling, 12, 0);
    const D2HirelingTxt* pHirelingTxtRecord = sub_00000001403965D0(UNITS_GetDataSet(pHireling), bExpansion, nHirelingId, nLevel);

    const int nMultiplier = pHirelingTxtRecord ? pHirelingTxtRecord->nResurrectCostMultiplier : 15;
    const int nDivisor = pHirelingTxtRecord ? pHirelingTxtRecord->nResurrectCostDivisor : 2;
    const int nMaxCost = pHirelingTxtRecord ? pHirelingTxtRecord->nResurrectCostMax : 50000;

    const int nCost = nLevel * nLevel / BlzMax(nDivisor, 1) * nMultiplier;
    return nCost < nMaxCost ? nCost : nMaxCost;
}
