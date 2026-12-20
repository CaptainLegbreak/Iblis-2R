#include <cmath>
#include <algorithm>

inline bool Clamp_140DD63A0(float* pValue, float fValue)
{
    if (fValue < 0.0f)
    {
        *pValue = 0.0f;
        return false;
    }
    bool bResult = false;
    if (fValue > 0.99f)
        *pValue = 0.99f;
    return bResult;
}

struct Solver_140DD63A0
{
    bool Solve(float fRatio, float fPhase, float fPeriod, float* pResult);
};

// Solves (k^2 - 1) r^2 + 2 (1 - k^2 cos(2 pi phase / period)) r ... for the root in [0, 0.99]: writes it to
// *pResult (0 when the ratio reaches 1 or the root is negative, 0.99 above that).
// 0x0000000140DD63A0
bool Solver_140DD63A0::Solve(float fRatio, float fPhase, float fPeriod, float* pResult)
{
    float fK = std::min(fRatio, 1.0f);
    if (fK == 1.0f)
    {
        *pResult = 0.0f;
        return false;
    }
    float fAngle = fPhase * 6.2831855f / fPeriod;
    float fK2 = fK * fK;
    float fA = fK2 - 1.0f;
    float fCos = (float)::cos((double)fAngle);
    float fB = (1.0f - fCos * fK2) * 2.0f;
    float fDisc = std::max(fB * fB - fA * 4.0f * fA, 0.0f);
    float fRoot = ((float)sqrt((double)fDisc) - fB) / (fA * 2.0f);
    *pResult = fRoot;
    return Clamp_140DD63A0(pResult, fRoot);
}
