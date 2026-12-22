struct Quad_140EAF130
{
    int a[4];
};

void sub_0000000140EA9E20(int nCount, float* pDest, const float* pEnd, const float* pFirst, int nFirstStep, const float* pSecond, int nSecondStep);   // 0x0000000140EA9E20

// The parameter is a small class of its own: that decides which register it is kept in.
struct FirstPerPlane_140EAF130
{
    int bFirstPerPlane;
    FirstPerPlane_140EAF130(int bFirstPerPlaneIn) : bFirstPerPlane(bFirstPerPlaneIn) {}
};

// For 16-wide blocks only: passes the row nRow of pBase on, with each of the two quad tables either as given (one per
// plane, 0x30 bytes apart) or, when only one quad is given, repeated for the three planes.
// 0x0000000140EAF130
void sub_0000000140EAF130(int nA, int* pBase, int nWidth, unsigned int nRow, const Quad_140EAF130* pFirst, FirstPerPlane_140EAF130 tFirstPerPlane, const Quad_140EAF130* pSecond, int bSecondPerPlane)
{
    if (nWidth != 16)
        return;
    struct
    {
        Quad_140EAF130 aFirst[3];
        Quad_140EAF130 aSecond[3];
    } __declspec(align(32)) tCopies;
    Quad_140EAF130* aFirst = tCopies.aFirst;
    Quad_140EAF130* aSecond = tCopies.aSecond;
    if (!tFirstPerPlane.bFirstPerPlane)
    {
        Quad_140EAF130 tQuad = *pFirst;
        aFirst[0] = tQuad;
        aFirst[1] = tQuad;
        aFirst[2] = tQuad;
        pFirst = aFirst;
    }
    if (!bSecondPerPlane && pSecond)
    {
        Quad_140EAF130 tQuad = *pSecond;
        aSecond[0] = tQuad;
        aSecond[1] = tQuad;
        aSecond[2] = tQuad;
        pSecond = aSecond;
    }
    sub_0000000140EA9E20(nA, (float*)pBase, (const float*)(pBase + nRow * 4), (const float*)pFirst, tFirstPerPlane.bFirstPerPlane ? 0x30 : 0, (const float*)pSecond, bSecondPerPlane ? 0x30 : 0);
}
