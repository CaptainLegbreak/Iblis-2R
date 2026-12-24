#include <emmintrin.h>

// Samples a float grid at a world position with bilinear filtering. The grid's scale and origin sit in 16-byte
// aligned storage inside the object; cell indices are clamped to the grid, or wrapped when the grid tiles.

struct Grid_141043180
{
    char aUnknown00[0x10];
    const float* pValues;               // 0x10
    char aStorage[2 * 16 + 15];         // 0x18 scale, then origin, at the first 16-byte boundary
    unsigned char nRowShift;            // 0x47
    int nWidth;                         // 0x48
    int nHeight;                        // 0x4C
};

union Int4_141043180
{
    __m128i v;
    int a[4];
};

struct Vec2_141043180
{
    float fX;
    float fY;
};

// 0x0000000141043180
float sub_0000000141043180(const Grid_141043180* pThis, const Vec2_141043180* pPos, int bWrap)
{
    const __m128* pAligned = (const __m128*)(((unsigned long long)pThis->aStorage + 15) & ~15ull);
    __m128 vPos = _mm_loadl_pi(_mm_setzero_ps(), (const __m64*)pPos);
    vPos = _mm_movelh_ps(vPos, vPos);
    __m128 vRel = _mm_sub_ps(vPos, pAligned[1]);
    __m128 vCell = _mm_mul_ps(vRel, pAligned[0]);

    __m128 vRound = _mm_add_ps(_mm_sub_ps(_mm_add_ps(_mm_set1_ps(8388608.0f), vCell), _mm_set1_ps(16777216.0f)),
                               _mm_set1_ps(8388608.0f));
    __m128 vFloor = _mm_add_ps(_mm_and_ps(_mm_cmplt_ps(vCell, vRound), _mm_set1_ps(-1.0f)), vRound);
    __m128 vFrac = _mm_sub_ps(vCell, vFloor);

    unsigned char nShift = pThis->nRowShift;
    __m128i vMask = _mm_setr_epi32(pThis->nWidth - 1, pThis->nHeight - 1, pThis->nWidth - 1, pThis->nHeight - 1);

    const __m128i& vLow = bWrap ? _mm_set1_epi32(0x80000000) : _mm_setzero_si128();
    const __m128i& vHigh = bWrap ? _mm_set1_epi32(0x7FFFFFFF) : vMask;
    const __m128i* pLow = &vLow;
    const __m128i* pHigh = &vHigh;

    __m128i vIndex = _mm_add_epi32(_mm_add_epi32(_mm_cvttps_epi32(vCell), _mm_srai_epi32(_mm_castps_si128(vRel), 31)),
                                   _mm_set_epi32(1, 1, 0, 0));
    __m128i vGreater = _mm_cmpgt_epi32(vIndex, *pLow);
    vIndex = _mm_or_si128(_mm_and_si128(vIndex, vGreater), _mm_andnot_si128(vGreater, *pLow));
    __m128i vLess = _mm_cmpgt_epi32(_mm_loadu_si128(pHigh), vIndex);
    vIndex = _mm_or_si128(_mm_and_si128(vLess, vIndex), _mm_andnot_si128(vLess, *pHigh));
    vIndex = _mm_castps_si128(_mm_and_ps(_mm_castsi128_ps(vIndex), _mm_castsi128_ps(vMask)));

    __m128i vRows = _mm_sll_epi32(vIndex, _mm_cvtsi32_si128(nShift));
    __m128 vCells = _mm_add_ps(_mm_shuffle_ps(_mm_castsi128_ps(vRows), _mm_castsi128_ps(vRows), 0xF5),
                               _mm_shuffle_ps(_mm_castsi128_ps(vIndex), _mm_castsi128_ps(vIndex), 0x88));
    __m128i vCellIndex = _mm_add_epi32(_mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(vRows), _mm_castsi128_ps(vRows), 0xF5)),
                                       _mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(vIndex), _mm_castsi128_ps(vIndex), 0x88)));
    (void)vCells;

    const float* pValues = pThis->pValues;
    unsigned i0 = _mm_cvtsi128_si32(vCellIndex);
    unsigned i1 = _mm_cvtsi128_si32(_mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(vCellIndex), _mm_castsi128_ps(vCellIndex), 0x55)));
    unsigned i2 = _mm_cvtsi128_si32(_mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(vCellIndex), _mm_castsi128_ps(vCellIndex), 0xAA)));
    unsigned i3 = _mm_cvtsi128_si32(_mm_castps_si128(_mm_shuffle_ps(_mm_castsi128_ps(vCellIndex), _mm_castsi128_ps(vCellIndex), 0xFF)));

    float fFracX = _mm_cvtss_f32(vFrac);
    float fFracY = _mm_cvtss_f32(_mm_shuffle_ps(vFrac, vFrac, 0x55));
    const char* pBytes = (const char*)pValues;
    unsigned o0 = i0 << 2, o1 = i1 << 2, o2 = i2 << 2, o3 = i3 << 2;
    float v0 = *(const float*)(pBytes + o0), v1 = *(const float*)(pBytes + o1);
    float v2 = *(const float*)(pBytes + o2), v3 = *(const float*)(pBytes + o3);
    float fTop = (v1 - v0) * fFracX + v0;
    float fBottom = (v3 - v2) * fFracX + v2;
    return (fBottom - fTop) * fFracY + fTop;
}
