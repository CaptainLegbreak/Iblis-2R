// 0x00000001402D5510: walks a path of 16-bit points from pFrom and finds where the walked distance reaches the
// straight-line distance from pOrigin (cell centres at +0.5), writing that point; false when the path never does.
extern "C" float __cdecl sqrtf(float);
extern "C" float __cdecl fabsf(float);
#pragma intrinsic(sqrtf, fabsf)

struct Point16_1402D5510
{
    unsigned short nX;
    unsigned short nY;
};

// 0x00000001402D5510
bool sub_00000001402D5510(Point16_1402D5510 tOrigin, Point16_1402D5510 tFrom, const Point16_1402D5510* pPath, int nCount, Point16_1402D5510* pOut)
{
    if (nCount < 1)
        return false;
    float fTravelled = 0.0f;
    const float fOriginX = (float)tOrigin.nX + 0.5f;
    const float fOriginY = (float)tOrigin.nY + 0.5f;
    float fPrevX = (float)tFrom.nX + 0.5f;
    float fPrevY = (float)tFrom.nY + 0.5f;
    for (long long i = 0; i < nCount; ++i)
    {
        const float fX = (float)pPath[i].nX + 0.5f;
        const float fY = (float)pPath[i].nY + 0.5f;
        const float fDX = fX - fPrevX;
        const float fDY = fY - fPrevY;
        const float fLengthSq = fDX * fDX + fDY * fDY;
        const float fLength = sqrtf(fLengthSq);
        const float fTotal = fLength + fTravelled;
        const float fReach = sqrtf((fY - fOriginY) * (fY - fOriginY) + (fX - fOriginX) * (fX - fOriginX));
        if (fTotal >= fReach)
        {
            const float fOffX = fPrevX - fOriginX;
            const float fOffY = fPrevY - fOriginY;
            float fDirX, fDirY;
            if (fLengthSq > 1.1754943508222875e-35f)
            {
                const float fInv = 1.0f / fLength;
                fDirX = fInv * fDX;
                fDirY = fInv * fDY;
            }
            else
            {
                fDirX = fDX;
                fDirY = fDY;
            }
            const float fB = (fOffY * fDirY + fOffX * fDirX - fTravelled) * 2.0f;
            if (fabsf(fB) > 1.1754943508222875e-35f)
            {
                const float fT = (fTravelled * fTravelled - (fOffY * fOffY + fOffX * fOffX)) / fB;
                Point16_1402D5510 tPoint;
                tPoint.nX = (unsigned short)(int)(fDirX * fT + fPrevX);
                tPoint.nY = (unsigned short)(int)(fDirY * fT + fPrevY);
                *pOut = tPoint;
                return true;
            }
        }
        fTravelled = fTotal;
        fPrevX = fX;
        fPrevY = fY;
    }
    return false;
}
