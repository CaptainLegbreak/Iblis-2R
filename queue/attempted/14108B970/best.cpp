struct Point_14108B970
{
    int x;                                  // 0x00
    int y;                                  // 0x04
};

// A strided view of points.
struct View_14108B970
{
    const char* pData;                      // 0x00
    int n08;                                // 0x08
    int nStride;                            // 0x0C

    const Point_14108B970& operator[](unsigned int nIndex) const
    {
        return *(const Point_14108B970*)(pData + nIndex * nStride);
    }
};

inline void Push_14108B970(Point_14108B970*& pOut, const Point_14108B970& tPoint)
{
    *pOut = tPoint;
    ++pOut;
}

// Evaluates a cubic Hermite segment for each of nCount points: from p0 to p1, with tangents given relative to the
// chord, at the parameter in afT, and writes the rounded-down points.
// 0x000000014108B970
bool sub_000000014108B970(Point_14108B970* pOut, const View_14108B970& tStart, const View_14108B970& tEnd,
                          const View_14108B970& tIn, const View_14108B970& tOut, const unsigned int* pIndices,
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
        const Point_14108B970& p0 = tStart[nIndex];
        const Point_14108B970& p1 = tEnd[nIndex];
        const Point_14108B970& m0 = tIn[nIndex];
        const Point_14108B970& m1 = tOut[nIndex];
        int dx = p1.x - p0.x;
        int dy = p1.y - p0.y;
        Point_14108B970 tPoint;
        tPoint.x = (int)((float)dx * h01 + (float)p0.x + (float)(m0.x + dx) * h10 + (float)(m1.x + dx) * h11);
        tPoint.y = (int)((float)dy * h01 + (float)p0.y + (float)(m0.y + dy) * h10 + (float)(m1.y + dy) * h11);
        Push_14108B970(pOut, tPoint);
        ++pT;
        ++pIndices;
        } while (--n);
    }
    return true;
}
