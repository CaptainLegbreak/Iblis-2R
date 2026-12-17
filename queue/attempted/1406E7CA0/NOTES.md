
## 2r-lanes0406-esk (esk), 2026-12-16 22:48:04

Code and relocations match270 B after official PGO normalization; final verdict DIFF:1 unwind scope versus3. Seventh member of established owner packet; do not submit or claim EQUAL. Native count8, limit10000, IDs6F5680. Three compiles included two corrected template constants (id and count); no broad search. Original-image guarded runner SHA25688ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; recovered pages excluded.

```cpp
#include <utility>
typedef union __declspec(intrin_type) __declspec(align(16)) __m128i { int a[4]; } __m128i;
typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float a[4]; } __m128;
extern "C" __m128i _mm_setzero_si128();
extern "C" __m128 _mm_setzero_ps();
extern "C" __m128i _mm_set_epi64x(long long,long long);
int sub_00000001406F5680(); // 0x00000001406F5680
int sub_0000000140087430(); // 0x0000000140087430
struct State_1406E7CA0;
State_1406E7CA0* sub_00000001406E7CA0();
using Pair_1406E7CA0=std::pair<unsigned long long,unsigned long long>;
// non-original: the range/value container constructor shape is inferred from its16-byte value plus zero tag.
struct Range_1406E7CA0 {
    Pair_1406E7CA0 value;
    int nTag;
    Range_1406E7CA0() : Range_1406E7CA0(Pair_1406E7CA0{}) {}
    Range_1406E7CA0(Pair_1406E7CA0 p) : value(p),nTag(0) {}
};
// non-original: inferred SIMD storage types spell observed zero blocks.
#pragma pack(push,4)
struct __declspec(align(16)) State_1406E7CA0 {
    int nId,nId2; Range_1406E7CA0 tRange; __m128i tBlock20;
    unsigned long long nCount; unsigned int nZero38; unsigned long long nLimit; unsigned short nZero44;
    unsigned long long nZero48; int (*pfnZero)(); State_1406E7CA0* (*pfnOwner)(); State_1406E7CA0* (*pfnOwner2)();
    unsigned long long nZero68; __m128i tBlock70; __m128i tBlock80; unsigned long long nZero90;
    __forceinline State_1406E7CA0(int nSecondId,int nFirstId) : nId(nFirstId),nId2(nSecondId) {
        tBlock20=_mm_setzero_si128();
        nCount=8;nZero38=0;nLimit=0x10000;nZero44=0;nZero48=0;
        pfnZero=sub_0000000140087430;
        pfnOwner=sub_00000001406E7CA0;pfnOwner2=sub_00000001406E7CA0;
        nZero68=0;tBlock70=_mm_set_epi64x(0,0);tBlock80=_mm_setzero_si128();nZero90=0;
    }
};
#pragma pack(pop)
// Returns the process-wide type-state singleton, initialized once with two type ids and its callbacks.
// 0x00000001406E7CA0
State_1406E7CA0* sub_00000001406E7CA0() { static State_1406E7CA0 s_State(sub_00000001406F5680(),sub_00000001406F5680()); return &s_State; }



```
