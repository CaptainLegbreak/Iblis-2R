extern "C" float __cdecl cosf(float x);
extern "C" float __cdecl sinf(float x);
#pragma function(cosf, sinf)

struct Vec2_1400D5780
{
    float x;
    float y;
};

struct Placer_1400D51E0
{
     __declspec(noalias) Vec2_1400D5780 Place(Vec2_1400D5780 tA, Vec2_1400D5780 tB, Vec2_1400D5780 tDirection);   // 0x00000001400D51E0
};

struct Fitter_1400D5020
{
    int nCount;
     __declspec(noalias) Vec2_1400D5780 Fit(int nCount, Vec2_1400D5780 tPoint, Vec2_1400D5780 tB, float* pScore);   // 0x00000001400D5020
};

inline Vec2_1400D5780 Rotate_1400D5780(Vec2_1400D5780 v, float fAngle)
{
    float fCos = cosf(fAngle);
    float fSin = sinf(fAngle);
    Vec2_1400D5780 r;
    r.x = v.x * fCos - v.y * fSin;
    r.y = v.x * fSin + v.y * fCos;
    return r;
}

struct TryAngle_1400D5780
{
    Vec2_1400D5780& tDirection;
    Placer_1400D51E0& tPlacer;
    Vec2_1400D5780& tA;
    Vec2_1400D5780& tB;
    Fitter_1400D5020& tFitter;
    float& fBest;
    Vec2_1400D5780& tBest;

    void operator()(float fAngle) const;
};

// Not original: noalias on the callees says what the link knew of their bodies, that they reach none of the memory this
// function keeps in registers across the calls.
// 0x00000001400D5780
void TryAngle_1400D5780::operator()(float fAngle) const
{
    Vec2_1400D5780 tRotated = Rotate_1400D5780(tDirection, fAngle);
    Vec2_1400D5780 tPoint = tPlacer.Place(tA, tB, tRotated);
    float fScore;
    Vec2_1400D5780 tFit = tFitter.Fit(tFitter.nCount, tPoint, tB, &fScore);
    if (fScore > fBest)
    {
        fBest = fScore;
        tBest = tFit;
    }
}
