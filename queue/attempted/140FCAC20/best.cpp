// Sets up a render target's size: drops what it held, stores the new texture, size and format, fills the aligned
// {width, height, width, height} vector and its reciprocal, keeps log2 of the width (0xFF when it is not a power of
// two), lets the target create itself, and notes whether a small power-of-two square-able layout applies.
#include <intrin.h>
#include <emmintrin.h>

struct Size_140FCAC20
{
    int nWidth;
    int nHeight;
};

extern Size_140FCAC20 g_00000001425322C0;   // 0x00000001425322C0
extern const __m128 g_0000000141738260;   // 0x0000000141738260

struct Shared_00000001405A5060;
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;
};
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780

inline unsigned char Log2OrInvalid_140FCAC20(unsigned int nValue)
{
    if (nValue == 0 || (nValue & (nValue - 1)) != 0)
        return 0xFF;
    unsigned long nBit;
    bool bFound = _BitScanReverse(&nBit, nValue) != 0;
    return (unsigned char)(nBit & -(int)bFound);
}

inline bool IsPow2_140FCAC20(unsigned int nValue)
{
    return nValue != 0 && (nValue & (nValue - 1)) == 0;
}

class Target_140FCAC20
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual bool Create();      // +0x20
    virtual void Release();     // +0x28

    SharedRef_00000001405A5060 tShared;          // 0x08
    void* pTexture;                              // 0x10
    char aVectors[0x2F];                         // 0x18 (two 16-byte aligned float4s inside)
    unsigned char nLog2Width;                    // 0x47
    Size_140FCAC20 tSize;                        // 0x48
    unsigned int nFormat;                        // 0x50
    char pad0x54[4];
    bool bSmallPow2;                             // 0x58
    char pad0x59[0x17];
    void* p70;                                   // 0x70
    void* p78;                                   // 0x78

    float* GetVectors() { return (float*)(((unsigned long long)aVectors + 15) & ~15ULL); }
    void Reset()
    {
        pTexture = nullptr;
        tSize = g_00000001425322C0;
        nFormat = 0;
        nLog2Width = 0;
    }
    bool Init(void* pNewTexture, const Size_140FCAC20* pSize, unsigned int nNewFormat);
};

// 0x0000000140FCAC20
bool Target_140FCAC20::Init(void* pNewTexture, const Size_140FCAC20* pSize, unsigned int nNewFormat)
{
    p70 = nullptr;
    p78 = nullptr;
    Release();
    sub_00000001405AD780(&tShared, nullptr);
    Reset();
    pTexture = pNewTexture;
    tSize = *pSize;
    nFormat = nNewFormat;
    float* pVectors = GetVectors();
    __m128 tPair = _mm_loadl_pi(_mm_setzero_ps(), (const __m64*)&tSize);
    __m128 tDims = _mm_cvtepi32_ps(_mm_castps_si128(_mm_movelh_ps(tPair, tPair)));
    __m128 tInv = _mm_div_ps(g_0000000141738260, tDims);
    _mm_storeu_ps(pVectors, tDims);
    _mm_storeu_ps(pVectors + 4, tInv);
    nLog2Width = Log2OrInvalid_140FCAC20(tSize.nWidth);
    if (!Create())
        return false;
    bSmallPow2 = nLog2Width <= 0x10 && IsPow2_140FCAC20(tSize.nHeight);
    return true;
}
