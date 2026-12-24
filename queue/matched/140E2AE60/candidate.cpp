struct Quad_140E2AE60
{
    int a[4];
};

void sub_0000000140E25B50(int nCount, float* pDest, const float* pEnd, const float* pFirst, int nFirstStep, const float* pSecond, int nSecondStep);   // 0x0000000140E25B50

// The parameter is a small class of its own: that decides which register it is kept in.
struct FirstPerPlane_140E2AE60
{
    int bFirstPerPlane;
    FirstPerPlane_140E2AE60(int bFirstPerPlaneIn) : bFirstPerPlane(bFirstPerPlaneIn) {}
};

// For 16-wide blocks only: passes the row nRow of pBase on, with each of the two quad tables either as given (one per
// plane, 0x30 bytes apart) or, when only one quad is given, repeated for the three planes.
// 0x0000000140E2AE60
void sub_0000000140E2AE60(int nA, int* pBase, int nWidth, unsigned int nRow, const Quad_140E2AE60* pFirst, FirstPerPlane_140E2AE60 tFirstPerPlane, const Quad_140E2AE60* pSecond, int bSecondPerPlane)
{
    if (nWidth != 16)
        return;
    struct
    {
        Quad_140E2AE60 aFirst[3];
        Quad_140E2AE60 aSecond[3];
    } __declspec(align(32)) tCopies;
    Quad_140E2AE60* aFirst = tCopies.aFirst;
    Quad_140E2AE60* aSecond = tCopies.aSecond;
    if (!tFirstPerPlane.bFirstPerPlane)
    {
        Quad_140E2AE60 tQuad = *pFirst;
        aFirst[0] = tQuad;
        aFirst[1] = tQuad;
        aFirst[2] = tQuad;
        pFirst = aFirst;
    }
    if (!bSecondPerPlane && pSecond)
    {
        Quad_140E2AE60 tQuad = *pSecond;
        aSecond[0] = tQuad;
        aSecond[1] = tQuad;
        aSecond[2] = tQuad;
        pSecond = aSecond;
    }
    sub_0000000140E25B50(nA, (float*)pBase, (const float*)(pBase + nRow * 4), (const float*)pFirst, tFirstPerPlane.bFirstPerPlane ? 0x30 : 0, (const float*)pSecond, bSecondPerPlane ? 0x30 : 0);
}
