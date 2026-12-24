// Writes one corner vector into every vertex of a quad list (four vertices per quad): its signs come from the
// object's flip flags (+8, and whether +9 and +0xA agree).
struct Vec4_140EAB330
{
    float x, y, z, w;
};

struct Flags_140EAB330
{
    char unk0x00[8];
    bool bFlipX;                            // 0x08
    unsigned char nA;                       // 0x09
    unsigned char nB;                       // 0x0A
};

struct Stream_140EAB330
{
    unsigned char* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

// 0x0000000140EAB330
void sub_0000000140EAB330(const Flags_140EAB330* pFlags, const Stream_140EAB330* pStream)
{
    unsigned int nStride = pStream->nStride;
    unsigned char* p = pStream->pData;
    unsigned char* pEnd = p + (nStride ? nStride * pStream->nCount : 16);
    bool bSame = pFlags->nB == pFlags->nA;
    Vec4_140EAB330 tValue;
    tValue.x = pFlags->bFlipX ? -1.0f : 1.0f;
    tValue.y = bSame ? 1.0f : -1.0f;
    tValue.z = pFlags->bFlipX ? 1.0f : 0.0f;
    tValue.w = bSame ? 0.0f : 1.0f;
    for (; p < pEnd; p += nStride * 4)
    {
        *(Vec4_140EAB330*)p = tValue;
        *(Vec4_140EAB330*)(p + nStride) = tValue;
        *(Vec4_140EAB330*)(p + nStride * 2) = tValue;
        *(Vec4_140EAB330*)(p + nStride * 3) = tValue;
    }
}
