// Builds the offsets of a line of n steps on each side across the segment (x0,y0)-(x1,y1): the origin, then for each
// step k the point k*v and -k*v, where v is the segment's perpendicular scaled to length 1 (squared length <= 3).
struct Element_1400850D0 { unsigned long long a; };
struct Array_1400850D0 { Element_1400850D0* pData; unsigned long long nCount; unsigned long long nCapacity:63; unsigned long long bNotOwned:1; };
void sub_00000001400850D0(Array_1400850D0*,unsigned long long); // 0x00000001400850D0

struct Point_14024EEE0
{
    int nX;
    int nY;
};

static __forceinline void Append_14024EEE0(Array_1400850D0* pArray, const Point_14024EEE0& tPoint)
{
    unsigned long long nIndex = (const Element_1400850D0*)&tPoint - pArray->pData;
    if (pArray->nCount == pArray->nCapacity)
        sub_00000001400850D0(pArray, pArray->nCapacity + 1);
    if (nIndex < pArray->nCount)
        pArray->pData[pArray->nCount] = pArray->pData[nIndex];
    else
        pArray->pData[pArray->nCount] = *(const Element_1400850D0*)&tPoint;
    ++pArray->nCount;
}

// 0x000000014024EEE0
void sub_000000014024EEE0(int nX0, int nY0, int nX1, int nY1, int nSteps, Array_1400850D0* pOut)
{
    sub_00000001400850D0(pOut, 2 * (long long)nSteps + 1);
    Point_14024EEE0 tOrigin = { 0, 0 };
    Append_14024EEE0(pOut, tOrigin);

    int nDX = nX1 - nX0;
    int nDY = nY1 - nY0;
    int nLength = nDY * nDY + nDX * nDX;
    if (nLength < 4)
    {
        nDX *= 4;
        nDY *= 4;
        nLength = nDY * nDY + nDX * nDX;
    }
    int nStepX = nLength < 16 ? nDY * 2 : nDY;
    int nStepY = -(nLength < 16 ? nDX * 2 : nDX);
    [&]() { while (nStepY * nStepY + nStepX * nStepX > 3)
    {
            nStepX /= 2;
            nStepY /= 2;
        } }();

        for (int i = 1; i <= nSteps; ++i)
        {
            Point_14024EEE0 tPositive = { nStepX * i, nStepY * i };
            Append_14024EEE0(pOut, tPositive);
            Point_14024EEE0 tNegative = { -nStepX * i, -nStepY * i };
            Append_14024EEE0(pOut, tNegative);
        }
    }
