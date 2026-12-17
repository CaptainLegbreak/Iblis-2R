#include <utility>
typedef union __declspec(intrin_type) __declspec(align(16)) __m128i { int a[4]; } __m128i;
typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float a[4]; } __m128;
extern "C" __m128i _mm_setzero_si128();
extern "C" __m128 _mm_setzero_ps();
extern "C" __m128i _mm_castps_si128(__m128);
extern "C" __m128i _mm_set_epi64x(long long,long long);
int sub_0000000140599BB0(); // 0x0000000140599BB0
int sub_0000000140087430(); // 0x0000000140087430
struct State_14057A070;
State_14057A070* sub_000000014057A070();
using Pair_14057A070=std::pair<unsigned long long,unsigned long long>;
// non-original: the range/value container constructor shape is inferred from its16-byte value plus zero tag.
struct Range_14057A070 {
    Pair_14057A070 value;
    int nTag;
    Range_14057A070() : Range_14057A070(Pair_14057A070{}) {}
    Range_14057A070(Pair_14057A070 p) : value(p),nTag(0) {}
};
// non-original: inferred SIMD storage types spell observed zero blocks.
struct State_14057A070 {
    int nId,nId2; Range_14057A070 tRange; __m128i tBlock20;
    unsigned long long nCount,nLimit; unsigned int nZero40; unsigned short nZero44;
    unsigned long long nZero48; int (*pfnZero)(); State_14057A070* (*pfnOwner)(); State_14057A070* (*pfnOwner2)();
    unsigned long long nZero68; __m128i tBlock70; __m128i tBlock80; unsigned long long nZero90;
    __forceinline State_14057A070(int nSecondId,int nFirstId) : nId(nFirstId),nId2(nSecondId) {
        tBlock20=_mm_setzero_si128();
        nCount=0;nLimit=1;nZero40=0;nZero44=0;nZero48=0;
        pfnZero=sub_0000000140087430;
        pfnOwner=sub_000000014057A070;pfnOwner2=sub_000000014057A070;
        nZero68=0;tBlock70=_mm_set_epi64x(0,0);tBlock80=_mm_castps_si128(_mm_setzero_ps());nZero90=0;
    }
};
// Returns the process-wide type-state singleton, initialized once with two type ids and its callbacks.
// 0x000000014057A070
State_14057A070* sub_000000014057A070() { static State_14057A070 s_State(sub_0000000140599BB0(),sub_0000000140599BB0()); return &s_State; }


