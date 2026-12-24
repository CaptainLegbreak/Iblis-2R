#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;
};
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;
};
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780

struct Size_141040A50
{
    int nWidth;                     // 0x00
    int nHeight;                    // 0x04
};

extern Size_141040A50 g_00000001425322C0;   // 0x00000001425322C0
extern const __m128 g_0000000141738260;     // 0x0000000141738260

struct Device_141040A50;

// A render target or texture: the device it belongs to, its size as floats with their reciprocals (kept in a
// 16-byte aligned spot), its width's log2 when that is a power of two, and its format.
class Surface_141040A50
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual bool Create();                  // 0x20
    virtual void Release();                 // 0x28

    SharedRef_00000001405A5060 tShared;     // 0x08
    Device_141040A50* pDevice;              // 0x10
    unsigned char aSizeRaw[0x2F];           // 0x18, holds two aligned float4s
    unsigned char nWidthLog2;               // 0x47
    Size_141040A50 tSize;                   // 0x48
    int nFormat;                            // 0x50
    char unk54[4];
    bool bPow2;                             // 0x58

    void Clear()
    {
        sub_00000001405AD780(&tShared, nullptr);
        pDevice = nullptr;
        tSize = g_00000001425322C0;
        nFormat = 0;
        nWidthLog2 = 0;
    }

    bool Init(Device_141040A50* pNewDevice, const Size_141040A50& tNewSize, int nNewFormat);
};

static inline bool IsPow2_141040A50(unsigned int n) { return n && !(n & (n - 1)); }

// 0x0000000141040A50
bool Surface_141040A50::Init(Device_141040A50* pNewDevice, const Size_141040A50& tNewSize, int nNewFormat)
{
    Release();
    Clear();
    pDevice = pNewDevice;
    tSize = tNewSize;
    nFormat = nNewFormat;

    float* pSize = (float*)(((unsigned long long)aSizeRaw + 15) & ~15ull);
    __m128 vSize = _mm_loadl_pi(_mm_setzero_ps(), (const __m64*)&tSize);
    vSize = _mm_cvtepi32_ps(_mm_castps_si128(_mm_movelh_ps(vSize, vSize)));
    __m128 vInverse = _mm_div_ps(g_0000000141738260, vSize);
    _mm_storeu_ps(pSize, vSize);
    _mm_storeu_ps(pSize + 4, vInverse);

    unsigned int nWidth = tSize.nWidth;
    unsigned char nLog2 = 0xFF;
    if (IsPow2_141040A50(nWidth))
    {
        unsigned long nIndex;
        nLog2 = _BitScanReverse(&nIndex, nWidth) ? (unsigned char)nIndex : 0;
    }
    nWidthLog2 = nLog2;

    if (!Create())
        return false;
    bPow2 = nWidthLog2 <= 16 && IsPow2_141040A50(tSize.nHeight);
    return true;
}
