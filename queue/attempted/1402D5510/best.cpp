// 0x00000001402D5510: walks a path of 16-bit points from pFrom and finds where the walked distance reaches the
// straight-line distance from pOrigin (cell centres at +0.5), writing that point; false when the path never does.
extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)
union __declspec(intrin_type) __declspec(align(16)) __m128 { float m128_f32[4]; };
extern "C" __m128 _mm_set_ss(float fValue);
extern "C" __m128 _mm_sqrt_ss(__m128 tValue);
extern "C" float _mm_cvtss_f32(__m128 tValue);
inline float Root(float value) { return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(value))); }

struct Point16_1402D5510
{
    unsigned int nPacked;
};
static __forceinline float CenterX(Point16_1402D5510 t) { return (float)(int)(t.nPacked & 0xFFFF) + 0.5f; }
static __forceinline float CenterY(Point16_1402D5510 t) { return (float)(int)(t.nPacked >> 16) + 0.5f; }

// 0x00000001402D5510
bool sub_00000001402D5510(Point16_1402D5510 tOrigin, Point16_1402D5510 tFrom, const Point16_1402D5510* pPath, int nCount, Point16_1402D5510* pOut)
{
    if (nCount < 1)
        return false;
    bool bFound = false;
    float fTravelled = 0.0f;
    const float fOriginX = CenterX(tOrigin);
    const float fOriginY = CenterY(tOrigin);
    float fPrevX = CenterX(tFrom);
    float fPrevY = CenterY(tFrom);
    for (long long i = 0; i < nCount; ++i)
    {
        const float fX = CenterX(pPath[i]);
        const float fY = CenterY(pPath[i]);
        const float fDX = fX - fPrevX;
        const float fDY = fY - fPrevY;
        const float fLengthSq = fDX * fDX + fDY * fDY;
        const float fLength = Root(fLengthSq);
        const float fTotal = fLength + fTravelled;
        const float fReach = Root((fY - fOriginY) * (fY - fOriginY) + (fX - fOriginX) * (fX - fOriginX));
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
            if ((float)fabs(fB) > 1.1754943508222875e-35f)
            {
                bFound = true;
                const float fT = (fTravelled * fTravelled - (fOffY * fOffY + fOffX * fOffX)) / fB;
                unsigned short aPoint[2];
                aPoint[0] = (unsigned short)(int)(fDirX * fT + fPrevX);
                aPoint[1] = (unsigned short)(int)(fDirY * fT + fPrevY);
                *pOut = *reinterpret_cast<Point16_1402D5510*>(aPoint);
                break;
            }
        }
        fTravelled = fTotal;
        fPrevX = fX;
        fPrevY = fY;
    }
    return bFound;
}
