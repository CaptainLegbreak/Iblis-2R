// 0x00000001401437D0  controller targeting
// D2R-only (controller targeting): converts a position (two floats, converted in place by 0x140334E20) into screen
// coordinates: truncated to int, minus the view offsets (0x1400B9B20, 0x1400B9B70), optionally adjusted by
// 0x1400C6510. A member: the object in rcx is not used.

struct D2FloatPointStrc
{
    float fX;                                        // +0x00
    float fY;                                        // +0x04
};

struct D2PointStrc
{
    int nX;                                          // +0x00
    int nY;                                          // +0x04
};

void sub_0000000140334E20(float* pX, float* pY);   // 0x0000000140334E20
int sub_00000001400B9B20();   // 0x00000001400B9B20
int sub_00000001400B9B70();   // 0x00000001400B9B70
void sub_00000001400C6510(int* pX, int* pY);   // 0x00000001400C6510

// 0x00000001401437D0
void sub_00000001401437D0(void* pUnused, D2FloatPointStrc tPosition, D2PointStrc* pPoint, bool bAdjust)
{
    sub_0000000140334E20(&tPosition.fX, &tPosition.fY);
    pPoint->nX = (int)tPosition.fX;
    pPoint->nY = (int)tPosition.fY;
    pPoint->nX -= sub_00000001400B9B20();
    pPoint->nY -= sub_00000001400B9B70();
    if (bAdjust)
    {
        sub_00000001400C6510(&pPoint->nX, &pPoint->nY);
    }
}
