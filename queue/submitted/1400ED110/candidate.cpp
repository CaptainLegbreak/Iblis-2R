extern "C" float __cdecl cosf(float x);
extern "C" float __cdecl sinf(float x);
#pragma function(cosf, sinf)

struct Vec2_1400ED110
{
    float x;
    float y;
};

struct Placer_1400ECA00
{
     __declspec(noalias) Vec2_1400ED110 Place(Vec2_1400ED110 tA, Vec2_1400ED110 tB, Vec2_1400ED110 tDirection);   // 0x00000001400ECA00
};

struct Fitter_1400EC840
{
    int nCount;
     __declspec(noalias) Vec2_1400ED110 Fit(int nCount, Vec2_1400ED110 tPoint, Vec2_1400ED110 tB, float* pScore);   // 0x00000001400EC840
};

inline Vec2_1400ED110 Rotate_1400ED110(Vec2_1400ED110 v, float fAngle)
{
    float fCos = cosf(fAngle);
    float fSin = sinf(fAngle);
    Vec2_1400ED110 r;
    r.x = v.x * fCos - v.y * fSin;
    r.y = v.x * fSin + v.y * fCos;
    return r;
}

struct TryAngle_1400ED110
{
    Vec2_1400ED110& tDirection;
    Placer_1400ECA00& tPlacer;
    Vec2_1400ED110& tA;
    Vec2_1400ED110& tB;
    Fitter_1400EC840& tFitter;
    float& fBest;
    Vec2_1400ED110& tBest;

    void operator()(float fAngle) const;
};

// Not original: noalias on the callees says what the link knew of their bodies, that they reach none of the memory this
// function keeps in registers across the calls.
// 0x00000001400ED110
void TryAngle_1400ED110::operator()(float fAngle) const
{
    Vec2_1400ED110 tRotated = Rotate_1400ED110(tDirection, fAngle);
    Vec2_1400ED110 tPoint = tPlacer.Place(tA, tB, tRotated);
    float fScore;
    Vec2_1400ED110 tFit = tFitter.Fit(tFitter.nCount, tPoint, tB, &fScore);
    if (fScore > fBest)
    {
        fBest = fScore;
        tBest = tFit;
    }
}
