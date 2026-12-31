// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_1407E3D70
{

extern "C" double fabs(double);
#pragma intrinsic(fabs)

struct Vector3_1407E3D70
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
};

struct Vector2_1407E3D70
{
    float x;
    float y;
};

inline float Abs_1407E3D70(float f)
{
    return (float)fabs(f);
}

inline float Sign_1407E3D70(float f)
{
    return f >= 0.0f ? 1.0f : -1.0f;
}

// Encodes a direction into two octahedral coordinates: projects it onto the octahedron and folds the lower half
// over the diagonals.
// 0x00000001407E3D70
static __declspec(noinline) Vector2_1407E3D70 sub_00000001407E3D70(const Vector3_1407E3D70* pDirection)
{
    float fScale = 1.0f / (Abs_1407E3D70(pDirection->x) + Abs_1407E3D70(pDirection->y) + Abs_1407E3D70(pDirection->z));
    float z = pDirection->z * fScale;
    float x = pDirection->x * fScale;
    float y = pDirection->y * fScale;
    float fU = z >= 0.0f ? x : (1.0f - Abs_1407E3D70(y)) * Sign_1407E3D70(x);
    float fV = z >= 0.0f ? y : (1.0f - Abs_1407E3D70(x)) * Sign_1407E3D70(y);
    Vector2_1407E3D70 tResult = { fU, fV };
    return tResult;
}

template<class A0> __forceinline Vector2_1407E3D70 Call(A0&& a0)
{
    return sub_00000001407E3D70((const Vector3_1407E3D70*)a0);
}
}
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Vector3_1407E3D70
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
};

struct Vector2_1407E3D70
{
    float x;
    float y;
};

static __forceinline Vector2_1407E3D70 Ask_sub_00000001407E3D70(const Vector3_1407E3D70* a0) { auto r = ::Known_1407E3D70::Call(a0); return *(Vector2_1407E3D70*)&r; }

static __forceinline Vector2_1407E3D70 Ask2(const Vector3_1407E3D70* a0) { const Known_1407E3D70::Vector2_1407E3D70 r = Known_1407E3D70::sub_00000001407E3D70((const Known_1407E3D70::Vector3_1407E3D70*)a0); const Vector2_1407E3D70 t = { r.x, r.y }; return t; }
extern long g_0000000141D5CC9C;   // 0x0000000141D5CC9C

struct Vertex_140890F10
{
    float aPosition[3];                     // 0x00
    float aColor[4];                        // 0x0C
    float fAlpha;                           // 0x1C
    int nUnknown20;                         // 0x20
    short nNormalU;                         // 0x24
    short nNormalV;                         // 0x26
    int nUnknown28;                         // 0x28
    short nTangentU;                        // 0x2C
    short nTangentV;                        // 0x2E
    float fSize;                            // 0x30
    float fScale;                           // 0x34
    int nUnknown38;                         // 0x38
    int nUnknown3C;                         // 0x3C
    int nMask;                              // 0x40
    int nUnknown44;                         // 0x44
    int nId;                                // 0x48

    Vertex_140890F10();
};

static inline const float& Clamp_140890F10(const float& fValue, const float& fLow, const float& fHigh)
{
    return fValue < fLow ? fLow : (fHigh < fValue ? fHigh : fValue);
}

// Sets up a vertex with its defaults: a downward normal packed as two octahedral shorts, and a new id.
// 0x0000000140890F10
Vertex_140890F10::Vertex_140890F10()
{
    aPosition[0] = 0.0f;
    aPosition[1] = 0.0f;
    aPosition[2] = 0.0f;
    aColor[0] = 191.0f;
    aColor[1] = 191.0f;
    aColor[2] = 191.0f;
    aColor[3] = 191.0f;
    fAlpha = 1.0f;
    nUnknown20 = -1;
    Vector3_1407E3D70 tNormal = { 0.0f, -1.0f, 0.0f };
    const Vector2_1407E3D70 tEncoded = Ask_sub_00000001407E3D70(&tNormal);
    const float aValue[2] = { tEncoded.x, tEncoded.y };
    const float fLow = -1.0f;
    const float fHigh = 1.0f;
    for (int i = 0; i < 2; ++i)
        (&nNormalU)[i] = (short)(Clamp_140890F10(aValue[i], fLow, fHigh) / (1.0f / 32767.0f));
    nUnknown28 = -1;
    nTangentU = -19203;
    nTangentV = -19203;
    fSize = 4.0f;
    fScale = 0.707f;
    nUnknown38 = 0;
    nUnknown3C = 0;
    nMask = 0xFFFFF;
    nUnknown44 = 1;
    nId = _InterlockedExchangeAdd(&g_0000000141D5CC9C, 1);
}
