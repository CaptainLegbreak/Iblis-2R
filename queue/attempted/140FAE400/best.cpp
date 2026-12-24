struct Point_140FAE400
{
    int nX;
    int nY;
};

struct Scaler_140FAE400
{
    int nUnknown00;
    Point_140FAE400 tPosition;      // 0x04
    Point_140FAE400 tScaled;        // 0x0C
    float fScale;                   // 0x14
};

// Recomputes the scaled position (position divided by the scale); a zero scale clears both points.
// 0x0000000140FAE400
Point_140FAE400 sub_0000000140FAE400(Scaler_140FAE400* pThis)
{
    if (pThis->fScale == 0.0f)
    {
        Point_140FAE400 tZero = {};
        pThis->tScaled = tZero;
        pThis->tPosition = tZero;
        return tZero;
    }
    float fInverse = 1.0f / pThis->fScale;
    Point_140FAE400 tScaled;
    tScaled.nX = (int)((float)pThis->tPosition.nX * fInverse);
    tScaled.nY = (int)((float)pThis->tPosition.nY * fInverse);
    pThis->tScaled = tScaled;
    return tScaled;
}
