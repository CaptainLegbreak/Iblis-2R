extern int g_0000000141F64F2C;            // 0x0000000141F64F2C
extern bool g_0000000141D23FF8[];         // 0x0000000141D23FF8

struct Vec4_140F3B7C0 { float x; float y; float z; float w; };
struct Source_140F3B7C0
{
    char pad00[0x28];
    char* pData;                // 0x28
    char pad30[4];
    unsigned int nStride;       // 0x34
    char pad38[0x98 - 0x38];
    Vec4_140F3B7C0 tColor;      // 0x98
    float fBlend;               // 0xA8
};
struct Result_140F3B7C0
{
    Vec4_140F3B7C0 tColor;      // 0x00
    float fSign;                // 0x10
    Vec4_140F3B7C0* pBegin;     // 0x18
    Vec4_140F3B7C0* pEnd;       // 0x20
    void* aZero[4];             // 0x28
    float fBlend;               // 0x48
    float fInvBlend;            // 0x4C
};

// 0x0000000140F3B7C0
Result_140F3B7C0 sub_0000000140F3B7C0(void* pUnused, Source_140F3B7C0* pSource, unsigned int nIndex, unsigned int nCount)
{
    Result_140F3B7C0 tResult;
    tResult.tColor = pSource->tColor;
    tResult.fSign = g_0000000141D23FF8[g_0000000141F64F2C] ? 1.0f : -1.0f;
    tResult.pBegin = (Vec4_140F3B7C0*)(pSource->pData + nIndex * pSource->nStride * 4);
    tResult.pEnd = tResult.pBegin + nCount * 4;
    tResult.aZero[0] = nullptr;
    tResult.aZero[1] = nullptr;
    tResult.aZero[2] = nullptr;
    tResult.aZero[3] = nullptr;
    tResult.fBlend = pSource->fBlend;
    tResult.fInvBlend = 1.0f - pSource->fBlend;
    return tResult;
}
