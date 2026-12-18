struct D2UnitStrc;

struct D2DynamicPathStrc
{
    unsigned char pad0000[0x40];
    D2UnitStrc* pUnit;
    unsigned int dwFlags;
    unsigned char pad004C[4];
    int nPathType;
    unsigned char pad0054[0x80 - 0x54];
    float fDirection;
    float fTargetDirection;
    float fTurnStep;
};

float PATH_WrapDirectionValue(float fValue, float fMin, float fMax); // 0x0000000140343890
int UNITS_GetUnitType(D2UnitStrc* pUnit); // 0x000000014034B9D0
extern const int gDirectionTurnSteps[64]; // 0x0000000141D00150

// 0x0000000140341530
void PATH_SetFacingDirection(D2DynamicPathStrc* pPath, float fDirection)
{
    const float fWrappedDirection = PATH_WrapDirectionValue(fDirection, 0.0f, 64.0f);
    switch (UNITS_GetUnitType(pPath->pUnit))
    {
    case 3:
        if ((pPath->dwFlags & 0x40) != 0)
            return;
        [[fallthrough]];
    case 2:
    case 4:
        pPath->fDirection = fWrappedDirection;
        return;
    default:
        const int nPreviousDirection = static_cast<int>(pPath->fDirection);
        const int nNewDirection = static_cast<int>(fWrappedDirection);
        pPath->fTargetDirection = fWrappedDirection;
        int nStep = gDirectionTurnSteps[static_cast<signed char>(nNewDirection - nPreviousDirection) & 0x3F];
        if (nStep != 0)
        {
            if (pPath->nPathType == 0x11)
                nStep = (nStep < 0 ? -1 : nStep > 0) * 8;
            pPath->fTurnStep = static_cast<float>(nStep);
        }
        else
            pPath->fDirection = fWrappedDirection;
        return;
    }
}
