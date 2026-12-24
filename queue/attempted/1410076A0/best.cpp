struct Point_1410076A0
{
    int x;                                  // 0x00
    int y;                                  // 0x04
};

// A strided view of points.
struct View_1410076A0
{
    const char* pData;                      // 0x00
    int n08;                                // 0x08
    int nStride;                            // 0x0C

    const Point_1410076A0& operator[](unsigned int nIndex) const
    {
        return *(const Point_1410076A0*)(pData + nIndex * nStride);
    }
};

inline void Push_1410076A0(Point_1410076A0*& pOut, const Point_1410076A0& tPoint)
{
    *pOut = tPoint;
    ++pOut;
}

// Evaluates a cubic Hermite segment for each of nCount points: from p0 to p1, with tangents given relative to the
// chord, at the parameter in afT, and writes the rounded-down points.
// 0x00000001410076A0
bool sub_00000001410076A0(Point_1410076A0* pOut, const View_1410076A0& tStart, const View_1410076A0& tEnd,
                          const View_1410076A0& tIn, const View_1410076A0& tOut, const unsigned int* pIndices,
                          const float* pT, unsigned int nCount)
{
    if (nCount)
    {
        unsigned long long n = nCount;
        do
        {
        float t = *pT;
        unsigned int nIndex = pIndices[0];
        float t2 = t * t;
        float t3 = t2 * t;
        float h11 = t3 - t2;
        float h10 = t - t2 + h11;
        float h01 = t2 - (h11 + h11);
        const Point_1410076A0& p0 = tStart[nIndex];
        const Point_1410076A0& p1 = tEnd[nIndex];
        const Point_1410076A0& m0 = tIn[nIndex];
        const Point_1410076A0& m1 = tOut[nIndex];
        int dx = p1.x - p0.x;
        int dy = p1.y - p0.y;
        Point_1410076A0 tPoint;
        tPoint.x = (int)((float)dx * h01 + (float)p0.x + (float)(m0.x + dx) * h10 + (float)(m1.x + dx) * h11);
        tPoint.y = (int)((float)dy * h01 + (float)p0.y + (float)(m0.y + dy) * h10 + (float)(m1.y + dy) * h11);
        Push_1410076A0(pOut, tPoint);
        ++pT;
        ++pIndices;
        } while (--n);
    }
    return true;
}
