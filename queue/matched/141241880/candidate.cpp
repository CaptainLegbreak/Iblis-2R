// The Debug build's source for this function (Iblis-2R-Debug 0x144F07250) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include <emmintrin.h>
#include <immintrin.h>
namespace dbg_144F08980 {
static __forceinline __m128i sub_0000000144F08980(const __m128i* pSource)
{
    return _mm_loadu_si128(pSource);
}

}
namespace dbg_144F089B0 {
static __forceinline __m128i sub_0000000144F089B0(const __m128i* pSource)
{
    return _mm_loadu_si128(pSource);
}

}
namespace dbg_144F089E0 {
typedef __declspec(align(1)) __m128i Vector16;     // sixteen bytes at any address

static __forceinline void sub_0000000144F089E0(void* pArg1, void* pArg2)
{
    *(Vector16*)pArg1 = *(Vector16*)pArg2;
}

}
static __forceinline __m128i sub_0000000144F08980(const unsigned int* a0) { return _mm_load_si128((const __m128i*)a0); }
static __forceinline __m128i sub_0000000144F089B0(const unsigned char* a0) { auto r_ = dbg_144F089B0::sub_0000000144F089B0((const __m128i*)a0); return *(__m128i*)&r_; }
static __forceinline void sub_0000000144F089E0(unsigned int* a0, __m128i a1) { dbg_144F089E0::sub_0000000144F089E0((void*)a0, (void*)&a1); }

// 0x0000000141241880
void sub_0000000141241880(unsigned int* pState, const unsigned char* pInput, unsigned long long nBlocks)
{
    __m128i vMsg;
    __m128i vMsg0, vMsg1, vMsg2, vMsg3;
    const __m128i vMask = _mm_set_epi64x((long long)0x0C0D0E0F08090A0Bull, (long long)0x0405060700010203ull);
    __m128i vState0 = sub_0000000144F08980(&pState[0]);
    __m128i vState1 = sub_0000000144F08980(&pState[4]);
    vState0 = _mm_shuffle_epi32(vState0, 0xB1);
    vState1 = _mm_shuffle_epi32(vState1, 0x1B);
    __m128i vTemp = vState0;
    vState0 = _mm_alignr_epi8(vState0, vState1, 8);
    vState1 = _mm_blend_epi16(vState1, vTemp, 0xF0);
    for (; nBlocks > 0; --nBlocks)
    {
        const __m128i vSave0 = vState0;
        const __m128i vSave1 = vState1;

        vMsg = sub_0000000144F089B0(pInput);
        vMsg0 = _mm_shuffle_epi8(vMsg, vMask);
        vMsg = _mm_add_epi32(vMsg0, _mm_set_epi64x((long long)0xE9B5DBA5B5C0FBCFull, (long long)0x71374491428A2F98ull));
        vState1 = _mm_sha256rnds2_epu32(vState1, vState0, vMsg);
        vMsg = _mm_shuffle_epi32(vMsg, 0x0E);
        vState0 = _mm_sha256rnds2_epu32(vState0, vState1, vMsg);
        vMsg1 = sub_0000000144F089B0(pInput + 16);
        vMsg1 = _mm_shuffle_epi8(vMsg1, vMask);
        vMsg = _mm_add_epi32(vMsg1, _mm_set_epi64x((long long)0xAB1C5ED5923F82A4ull, (long long)0x59F111F13956C25Bull));
        vState1 = _mm_sha256rnds2_epu32(vState1, vState0, vMsg);
        vMsg = _mm_shuffle_epi32(vMsg, 0x0E);
        vState0 = _mm_sha256rnds2_epu32(vState0, vState1, vMsg);
        vMsg0 = _mm_sha256msg1_epu32(vMsg0, vMsg1);
        vMsg2 = sub_0000000144F089B0(pInput + 32);
        vMsg2 = _mm_shuffle_epi8(vMsg2, vMask);
        vMsg = _mm_add_epi32(vMsg2, _mm_set_epi64x((long long)0x550C7DC3243185BEull, (long long)0x12835B01D807AA98ull));
        vState1 = _mm_sha256rnds2_epu32(vState1, vState0, vMsg);
        vMsg = _mm_shuffle_epi32(vMsg, 0x0E);
        vState0 = _mm_sha256rnds2_epu32(vState0, vState1, vMsg);
        vMsg1 = _mm_sha256msg1_epu32(vMsg1, vMsg2);
        vMsg3 = sub_0000000144F089B0(pInput + 48);
        vMsg3 = _mm_shuffle_epi8(vMsg3, vMask);
        vMsg = _mm_add_epi32(vMsg3, _mm_set_epi64x((long long)0xC19BF1749BDC06A7ull, (long long)0x80DEB1FE72BE5D74ull));
        vState1 = _mm_sha256rnds2_epu32(vState1, vState0, vMsg);
        vTemp = _mm_alignr_epi8(vMsg3, vMsg2, 4);
        vMsg0 = _mm_add_epi32(vMsg0, vTemp);
        vMsg0 = _mm_sha256msg2_epu32(vMsg0, vMsg3);
        vMsg = _mm_shuffle_epi32(vMsg, 0x0E);
        vState0 = _mm_sha256rnds2_epu32(vState0, vState1, vMsg);
        vMsg2 = _mm_sha256msg1_epu32(vMsg2, vMsg3);
        vMsg = _mm_add_epi32(vMsg0, _mm_set_epi64x((long long)0x240CA1CC0FC19DC6ull, (long long)0xEFBE4786E49B69C1ull));
        vState1 = _mm_sha256rnds2_epu32(vState1, vState0, vMsg);
        vTemp = _mm_alignr_epi8(vMsg0, vMsg3, 4);
        vMsg1 = _mm_add_epi32(vMsg1, vTemp);
        vMsg1 = _mm_sha256msg2_epu32(vMsg1, vMsg0);
        vMsg = _mm_shuffle_epi32(vMsg, 0x0E);
        vState0 = _mm_sha256rnds2_epu32(vState0, vState1, vMsg);
        vMsg3 = _mm_sha256msg1_epu32(vMsg3, vMsg0);
        vMsg = _mm_add_epi32(vMsg1, _mm_set_epi64x((long long)0x76F988DA5CB0A9DCull, (long long)0x4A7484AA2DE92C6Full));
        vState1 = _mm_sha256rnds2_epu32(vState1, vState0, vMsg);
        vTemp = _mm_alignr_epi8(vMsg1, vMsg0, 4);
        vMsg2 = _mm_add_epi32(vMsg2, vTemp);
        vMsg2 = _mm_sha256msg2_epu32(vMsg2, vMsg1);
        vMsg = _mm_shuffle_epi32(vMsg, 0x0E);
        vState0 = _mm_sha256rnds2_epu32(vState0, vState1, vMsg);
        vMsg0 = _mm_sha256msg1_epu32(vMsg0, vMsg1);
        vMsg = _mm_add_epi32(vMsg2, _mm_set_epi64x((long long)0xBF597FC7B00327C8ull, (long long)0xA831C66D983E5152ull));
        vState1 = _mm_sha256rnds2_epu32(vState1, vState0, vMsg);
        vTemp = _mm_alignr_epi8(vMsg2, vMsg1, 4);
        vMsg3 = _mm_add_epi32(vMsg3, vTemp);
        vMsg3 = _mm_sha256msg2_epu32(vMsg3, vMsg2);
        vMsg = _mm_shuffle_epi32(vMsg, 0x0E);
        vState0 = _mm_sha256rnds2_epu32(vState0, vState1, vMsg);
        vMsg1 = _mm_sha256msg1_epu32(vMsg1, vMsg2);
        vMsg = _mm_add_epi32(vMsg3, _mm_set_epi64x((long long)0x1429296706CA6351ull, (long long)0xD5A79147C6E00BF3ull));
        vState1 = _mm_sha256rnds2_epu32(vState1, vState0, vMsg);
        vTemp = _mm_alignr_epi8(vMsg3, vMsg2, 4);
        vMsg0 = _mm_add_epi32(vMsg0, vTemp);
        vMsg0 = _mm_sha256msg2_epu32(vMsg0, vMsg3);
        vMsg = _mm_shuffle_epi32(vMsg, 0x0E);
        vState0 = _mm_sha256rnds2_epu32(vState0, vState1, vMsg);
        vMsg2 = _mm_sha256msg1_epu32(vMsg2, vMsg3);
        vMsg = _mm_add_epi32(vMsg0, _mm_set_epi64x((long long)0x53380D134D2C6DFCull, (long long)0x2E1B213827B70A85ull));
        vState1 = _mm_sha256rnds2_epu32(vState1, vState0, vMsg);
        vTemp = _mm_alignr_epi8(vMsg0, vMsg3, 4);
        vMsg1 = _mm_add_epi32(vMsg1, vTemp);
        vMsg1 = _mm_sha256msg2_epu32(vMsg1, vMsg0);
        vMsg = _mm_shuffle_epi32(vMsg, 0x0E);
        vState0 = _mm_sha256rnds2_epu32(vState0, vState1, vMsg);
        vMsg3 = _mm_sha256msg1_epu32(vMsg3, vMsg0);
        vMsg = _mm_add_epi32(vMsg1, _mm_set_epi64x((long long)0x92722C8581C2C92Eull, (long long)0x766A0ABB650A7354ull));
        vState1 = _mm_sha256rnds2_epu32(vState1, vState0, vMsg);
        vTemp = _mm_alignr_epi8(vMsg1, vMsg0, 4);
        vMsg2 = _mm_add_epi32(vMsg2, vTemp);
        vMsg2 = _mm_sha256msg2_epu32(vMsg2, vMsg1);
        vMsg = _mm_shuffle_epi32(vMsg, 0x0E);
        vState0 = _mm_sha256rnds2_epu32(vState0, vState1, vMsg);
        vMsg0 = _mm_sha256msg1_epu32(vMsg0, vMsg1);
        vMsg = _mm_add_epi32(vMsg2, _mm_set_epi64x((long long)0xC76C51A3C24B8B70ull, (long long)0xA81A664BA2BFE8A1ull));
        vState1 = _mm_sha256rnds2_epu32(vState1, vState0, vMsg);
        vTemp = _mm_alignr_epi8(vMsg2, vMsg1, 4);
        vMsg3 = _mm_add_epi32(vMsg3, vTemp);
        vMsg3 = _mm_sha256msg2_epu32(vMsg3, vMsg2);
        vMsg = _mm_shuffle_epi32(vMsg, 0x0E);
        vState0 = _mm_sha256rnds2_epu32(vState0, vState1, vMsg);
        vMsg1 = _mm_sha256msg1_epu32(vMsg1, vMsg2);
        vMsg = _mm_add_epi32(vMsg3, _mm_set_epi64x((long long)0x106AA070F40E3585ull, (long long)0xD6990624D192E819ull));
        vState1 = _mm_sha256rnds2_epu32(vState1, vState0, vMsg);
        vTemp = _mm_alignr_epi8(vMsg3, vMsg2, 4);
        vMsg0 = _mm_add_epi32(vMsg0, vTemp);
        vMsg0 = _mm_sha256msg2_epu32(vMsg0, vMsg3);
        vMsg = _mm_shuffle_epi32(vMsg, 0x0E);
        vState0 = _mm_sha256rnds2_epu32(vState0, vState1, vMsg);
        vMsg2 = _mm_sha256msg1_epu32(vMsg2, vMsg3);
        vMsg = _mm_add_epi32(vMsg0, _mm_set_epi64x((long long)0x34B0BCB52748774Cull, (long long)0x1E376C0819A4C116ull));
        vState1 = _mm_sha256rnds2_epu32(vState1, vState0, vMsg);
        vTemp = _mm_alignr_epi8(vMsg0, vMsg3, 4);
        vMsg1 = _mm_add_epi32(vMsg1, vTemp);
        vMsg1 = _mm_sha256msg2_epu32(vMsg1, vMsg0);
        vMsg = _mm_shuffle_epi32(vMsg, 0x0E);
        vState0 = _mm_sha256rnds2_epu32(vState0, vState1, vMsg);
        vMsg3 = _mm_sha256msg1_epu32(vMsg3, vMsg0);
        vMsg = _mm_add_epi32(vMsg1, _mm_set_epi64x((long long)0x682E6FF35B9CCA4Full, (long long)0x4ED8AA4A391C0CB3ull));
        vState1 = _mm_sha256rnds2_epu32(vState1, vState0, vMsg);
        vTemp = _mm_alignr_epi8(vMsg1, vMsg0, 4);
        vMsg2 = _mm_add_epi32(vMsg2, vTemp);
        vMsg2 = _mm_sha256msg2_epu32(vMsg2, vMsg1);
        vMsg = _mm_shuffle_epi32(vMsg, 0x0E);
        vState0 = _mm_sha256rnds2_epu32(vState0, vState1, vMsg);
        vMsg = _mm_add_epi32(vMsg2, _mm_set_epi64x((long long)0x8CC7020884C87814ull, (long long)0x78A5636F748F82EEull));
        vState1 = _mm_sha256rnds2_epu32(vState1, vState0, vMsg);
        vTemp = _mm_alignr_epi8(vMsg2, vMsg1, 4);
        vMsg3 = _mm_add_epi32(vMsg3, vTemp);
        vMsg3 = _mm_sha256msg2_epu32(vMsg3, vMsg2);
        vMsg = _mm_shuffle_epi32(vMsg, 0x0E);
        vState0 = _mm_sha256rnds2_epu32(vState0, vState1, vMsg);
        vMsg = _mm_add_epi32(vMsg3, _mm_set_epi64x((long long)0xC67178F2BEF9A3F7ull, (long long)0xA4506CEB90BEFFFAull));
        vState1 = _mm_sha256rnds2_epu32(vState1, vState0, vMsg);
        vMsg = _mm_shuffle_epi32(vMsg, 0x0E);
        vState0 = _mm_sha256rnds2_epu32(vState0, vState1, vMsg);
        vState0 = _mm_add_epi32(vState0, vSave0);
        vState1 = _mm_add_epi32(vState1, vSave1);
        pInput += 64;
    }
    vState0 = _mm_shuffle_epi32(vState0, 0x1B);
    vState1 = _mm_shuffle_epi32(vState1, 0xB1);
    vTemp = vState0;
    vState0 = _mm_blend_epi16(vState0, vState1, 0xF0);
    vState1 = _mm_alignr_epi8(vState1, vTemp, 8);
    sub_0000000144F089E0(&pState[0], vState0);
    sub_0000000144F089E0(&pState[4], vState1);
}
