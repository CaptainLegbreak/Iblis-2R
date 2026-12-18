struct D2FixedPointCoords
{
    unsigned int nX;
    unsigned int nY;
};

struct D2DynamicPathStrc
{
    D2FixedPointCoords tPosition;
    unsigned char pad0008[0x80 - 8];
    float fDirection;
    float fTargetDirection;
};

int PATH_GetDirectionBetweenFixedPoints(D2FixedPointCoords tFrom, D2FixedPointCoords tTo); // 0x0000000140380BB0
void PATH_SetFacingDirection(D2DynamicPathStrc* pPath, float fDirection); // 0x0000000140341530

// 0x00000001403416C0
void PATH_FacePoint(D2DynamicPathStrc* pPath, int nX, int nY, int bImmediate)
{
    if (!pPath)
        return;

    const D2FixedPointCoords tTarget{
        (static_cast<unsigned int>(nX) << 16) + 0x8000,
        (static_cast<unsigned int>(nY) << 16) + 0x8000
    };
    const unsigned char nDirection = static_cast<unsigned char>(
        PATH_GetDirectionBetweenFixedPoints(pPath->tPosition, tTarget));
    if (bImmediate)
    {
        const float fDirection = static_cast<float>(nDirection & 0x3F);
        pPath->fDirection = fDirection;
        pPath->fTargetDirection = fDirection;
    }
    else
        PATH_SetFacingDirection(pPath, static_cast<float>(nDirection));
}
