struct D2FixedPointCoords
{
    unsigned int nX;
    unsigned int nY;
};

void sub_0000000140380BD0(D2FixedPointCoords tFrom, D2FixedPointCoords tTo, D2FixedPointCoords* pVector, int* pDirection); // 0x0000000140380BD0

// 0x0000000140380BB0
int PATH_GetDirectionBetweenFixedPoints(D2FixedPointCoords tFrom, D2FixedPointCoords tTo)
{
    D2FixedPointCoords tVector;
    int nDirection;
    sub_0000000140380BD0(tFrom, tTo, &tVector, &nDirection);
    return nDirection;
}
