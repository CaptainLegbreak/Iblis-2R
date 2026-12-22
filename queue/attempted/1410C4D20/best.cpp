#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0

struct Size_1410C4D20
{
    int nWidth;                     // 0x00
    int nHeight;                    // 0x04
};

extern Size_1410C4D20 g_0000000142621E20;   // 0x0000000142621E20
extern const __m128 g_0000000141824F20;     // 0x0000000141824F20

struct Device_1410C4D20;

// A render target or texture: the device it belongs to, its size as floats with their reciprocals (kept in a
// 16-byte aligned spot), its width's log2 when that is a power of two, and its format.
class Surface_1410C4D20
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual bool Create();                  // 0x20
    virtual void Release();                 // 0x28

    SharedRef_0000000140614050 tShared;     // 0x08
    Device_1410C4D20* pDevice;              // 0x10
    unsigned char aSizeRaw[0x2F];           // 0x18, holds two aligned float4s
    unsigned char nWidthLog2;               // 0x47
    Size_1410C4D20 tSize;                   // 0x48
    int nFormat;                            // 0x50
    char unk54[4];
    bool bPow2;                             // 0x58

    void Clear()
    {
        sub_000000014061D0E0(&tShared, nullptr);
        pDevice = nullptr;
        tSize = g_0000000142621E20;
        nFormat = 0;
        nWidthLog2 = 0;
    }

    bool Init(Device_1410C4D20* pNewDevice, const Size_1410C4D20& tNewSize, int nNewFormat);
};

static inline bool IsPow2_1410C4D20(unsigned int n) { return n && !(n & (n - 1)); }

// 0x00000001410C4D20
bool Surface_1410C4D20::Init(Device_1410C4D20* pNewDevice, const Size_1410C4D20& tNewSize, int nNewFormat)
{
    Release();
    Clear();
    pDevice = pNewDevice;
    tSize = tNewSize;
    nFormat = nNewFormat;

    float* pSize = (float*)(((unsigned long long)aSizeRaw + 15) & ~15ull);
    __m128 vSize = _mm_loadl_pi(_mm_setzero_ps(), (const __m64*)&tSize);
    vSize = _mm_cvtepi32_ps(_mm_castps_si128(_mm_movelh_ps(vSize, vSize)));
    __m128 vInverse = _mm_div_ps(g_0000000141824F20, vSize);
    _mm_storeu_ps(pSize, vSize);
    _mm_storeu_ps(pSize + 4, vInverse);

    unsigned int nWidth = tSize.nWidth;
    unsigned char nLog2 = 0xFF;
    if (IsPow2_1410C4D20(nWidth))
    {
        unsigned long nIndex;
        nLog2 = _BitScanReverse(&nIndex, nWidth) ? (unsigned char)nIndex : 0;
    }
    nWidthLog2 = nLog2;

    if (!Create())
        return false;
    bPow2 = nWidthLog2 <= 16 && IsPow2_1410C4D20(tSize.nHeight);
    return true;
}
