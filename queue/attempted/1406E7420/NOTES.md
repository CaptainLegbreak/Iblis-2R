
## 2r-lanes0406-esk (esk), 2026-12-16 21:53:48

Original-image compatibility: authenticated original88ea guarded runner; recovered and missing pages excluded. Full brief reviewed.

One compile, all270 code bytes/relocations exact after PGO guard normalization; rejected solely one compiler unwind scope versus three native. This variant has count4,64-bit limit0x100 at38,zero32 at40; exact source adapted from proven family without broad search. Same owner-side normalizer blocker as prior five packet entries. Not EQUAL/not submitted. Full source retained.
```cpp
#include <utility>
typedef union __declspec(intrin_type) __declspec(align(16)) __m128i { int a[4]; } __m128i;
typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float a[4]; } __m128;
extern "C" __m128i _mm_setzero_si128();
extern "C" __m128 _mm_setzero_ps();
extern "C" __m128i _mm_set_epi64x(long long,long long);
int sub_00000001406F58C0(); // 0x00000001406F58C0
int sub_0000000140087430(); // 0x0000000140087430
struct State_1406E7420;
State_1406E7420* sub_00000001406E7420();
using Pair_1406E7420=std::pair<unsigned long long,unsigned long long>;
// non-original: the range/value container constructor shape is inferred from its16-byte value plus zero tag.
struct Range_1406E7420 {
    Pair_1406E7420 value;
    int nTag;
    Range_1406E7420() : Range_1406E7420(Pair_1406E7420{}) {}
    Range_1406E7420(Pair_1406E7420 p) : value(p),nTag(0) {}
};
// non-original: inferred SIMD storage types spell observed zero blocks.
#pragma pack(push,4)
struct __declspec(align(16)) State_1406E7420 {
    int nId,nId2; Range_1406E7420 tRange; __m128i tBlock20;
    unsigned long long nCount; unsigned long long nLimit; unsigned int nZero40; unsigned short nZero44;
    unsigned long long nZero48; int (*pfnZero)(); State_1406E7420* (*pfnOwner)(); State_1406E7420* (*pfnOwner2)();
    unsigned long long nZero68; __m128i tBlock70; __m128i tBlock80; unsigned long long nZero90;
    __forceinline State_1406E7420(int nSecondId,int nFirstId) : nId(nFirstId),nId2(nSecondId) {
        tBlock20=_mm_setzero_si128();
        nCount=4;nLimit=0x100;nZero40=0;nZero44=0;nZero48=0;
        pfnZero=sub_0000000140087430;
        pfnOwner=sub_00000001406E7420;pfnOwner2=sub_00000001406E7420;
        nZero68=0;tBlock70=_mm_set_epi64x(0,0);tBlock80=_mm_setzero_si128();nZero90=0;
    }
};
#pragma pack(pop)
// Returns the process-wide type-state singleton, initialized once with two type ids and its callbacks.
// 0x00000001406E7420
State_1406E7420* sub_00000001406E7420() { static State_1406E7420 s_State(sub_00000001406F58C0(),sub_00000001406F58C0()); return &s_State; }



```
