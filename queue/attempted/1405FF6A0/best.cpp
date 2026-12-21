// Checks a list of angular constraints: each one's angle (base + offset), wrapped by a full turn toward its
// [min, max] range, must fall inside that range. A type-1 constraint out of range is pulled back by setting its
// offset from its rest value; a type-2 constraint out of range raises the caller's flag. Returns true when all were
// in range.

struct Constraint_1405FF6A0
{
    char aUnk0x00[0x0C];
    int nType;                          // 0x0C
    char aUnk0x10[0x0C];
    float fMin;                         // 0x1C
    float fRest;                        // 0x20
    float fMax;                         // 0x24
    char aUnk0x28[0x08];
    float fBase;                        // 0x30
    float fOffset;                      // 0x34
};

struct ConstraintList_1405FF6A0
{
    Constraint_1405FF6A0** ppData;      // 0x00
    unsigned long long nCount;          // 0x08
};

static inline float WrapToRange_1405FF6A0(float fAngle, float fMin, float fMax)
{
    if (fAngle < fMin)
    {
        if (fMax - fAngle >= 6.2831855f)
            fAngle += 6.2831855f;
    }
    else if (fAngle > fMax)
    {
        if (fAngle - fMin >= 6.2831855f)
            fAngle += -6.2831855f;
    }
    return fAngle;
}

struct Solver_1405FF6A0
{
    bool sub_00000001405FF6A0(const ConstraintList_1405FF6A0& list, bool* pLimitHit);
};

// 0x00000001405FF6A0
bool Solver_1405FF6A0::sub_00000001405FF6A0(const ConstraintList_1405FF6A0& list, bool* pLimitHit)
{
    bool bAllInRange = true;
    for (Constraint_1405FF6A0** ppIt = list.ppData; ppIt != list.ppData + list.nCount; ++ppIt)
    {
        Constraint_1405FF6A0* pConstraint = *ppIt;
        float fAngle = WrapToRange_1405FF6A0(pConstraint->fBase + pConstraint->fOffset, pConstraint->fMin, pConstraint->fMax);
        if (fAngle >= pConstraint->fMin && fAngle <= pConstraint->fMax)
            continue;

        if (pConstraint->nType == 1)
        {
            bAllInRange = false;
            pConstraint->fOffset = WrapToRange_1405FF6A0(pConstraint->fBase + pConstraint->fRest, pConstraint->fMin, pConstraint->fMax);
        }
        else if (pConstraint->nType == 2)
        {
            bAllInRange = false;
            *pLimitHit = true;
        }
    }
    return bAllInRange;
}
