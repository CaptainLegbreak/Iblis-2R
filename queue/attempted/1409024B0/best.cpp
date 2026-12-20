extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Vector3_140854F20
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
};

struct Vector2_140854F20
{
    float x;
    float y;
};

Vector2_140854F20 sub_0000000140854F20(const Vector3_140854F20* pDirection);   // 0x0000000140854F20

extern long g_0000000141E4EA44;   // 0x0000000141E4EA44

struct Vertex_1409024B0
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

    Vertex_1409024B0();
};

static inline const float& Clamp_1409024B0(const float& fValue, const float& fLow, const float& fHigh)
{
    return fValue < fLow ? fLow : (fHigh < fValue ? fHigh : fValue);
}

// Sets up a vertex with its defaults: a downward normal packed as two octahedral shorts, and a new id.
// 0x00000001409024B0
Vertex_1409024B0::Vertex_1409024B0()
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
    Vector3_140854F20 tNormal = { 0.0f, -1.0f, 0.0f };
    Vector2_140854F20 tEncoded = sub_0000000140854F20(&tNormal);
    float fLow = -1.0f;
    float fHigh = 1.0f;
    nNormalU = (short)(Clamp_1409024B0(tEncoded.x, fLow, fHigh) * 32767.0f);
    nNormalV = (short)(Clamp_1409024B0(tEncoded.y, fLow, fHigh) * 32767.0f);
    nUnknown28 = -1;
    nTangentU = -19203;
    nTangentV = -19203;
    fSize = 4.0f;
    fScale = 0.707f;
    nUnknown38 = 0;
    nUnknown3C = 0;
    nMask = 0xFFFFF;
    nUnknown44 = 1;
    nId = _InterlockedExchangeAdd(&g_0000000141E4EA44, 1);
}
