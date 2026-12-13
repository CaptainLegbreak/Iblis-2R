struct Point_1410326D0
{
    int nX;
    int nY;
};

struct Scaler_1410326D0
{
    int nUnknown00;
    Point_1410326D0 tPosition;      // 0x04
    Point_1410326D0 tScaled;        // 0x0C
    float fScale;                   // 0x14
};

// Recomputes the scaled position (position divided by the scale); a zero scale clears both points.
// 0x00000001410326D0
Point_1410326D0 sub_00000001410326D0(Scaler_1410326D0* pThis)
{
    if (pThis->fScale == 0.0f)
    {
        Point_1410326D0 tZero = {};
        pThis->tScaled = tZero;
        pThis->tPosition = tZero;
        return tZero;
    }
    float fInverse = 1.0f / pThis->fScale;
    Point_1410326D0 tScaled;
    tScaled.nX = (int)((float)pThis->tPosition.nX * fInverse);
    tScaled.nY = (int)((float)pThis->tPosition.nY * fInverse);
    pThis->tScaled = tScaled;
    return tScaled;
}
