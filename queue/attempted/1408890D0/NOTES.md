
## 2r-lanes0406-esk (esk), 2026-12-16 21:15:31

Original-image compatibility: authenticated original88ea guarded runner; recovered/absent ranges excluded. Full brief reviewed.

One fresh compile of the already-proved real std::pair range/delegating-constructor shape: after guarded PGO layout every270 code byte/relocation compares, then unwind check reports one entry in compiler object versus three original entries. Same owner-side normalizer limitation as5451D0,57A070,8891E0; no further equivalent compiles. NOT EQUAL and not submitted. Full source below for owner repair/retry.
```cpp
#include <utility>
typedef union __declspec(intrin_type) __declspec(align(16)) __m128i { int a[4]; } __m128i;
typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float a[4]; } __m128;
extern "C" __m128i _mm_setzero_si128();
extern "C" __m128 _mm_setzero_ps();
extern "C" __m128i _mm_set_epi64x(long long,long long);
int sub_00000001405B9DB0(); // 0x00000001405B9DB0
int sub_0000000140087430(); // 0x0000000140087430
struct State_1408890D0;
State_1408890D0* sub_00000001408890D0();
using Pair_1408890D0=std::pair<unsigned long long,unsigned long long>;
// non-original: the range/value container constructor shape is inferred from its16-byte value plus zero tag.
struct Range_1408890D0 {
    Pair_1408890D0 value;
    int nTag;
    Range_1408890D0() : Range_1408890D0(Pair_1408890D0{}) {}
    Range_1408890D0(Pair_1408890D0 p) : value(p),nTag(0) {}
};
// non-original: inferred SIMD storage types spell observed zero blocks.
#pragma pack(push,4)
struct __declspec(align(16)) State_1408890D0 {
    int nId,nId2; Range_1408890D0 tRange; __m128i tBlock20;
    unsigned long long nCount; unsigned int nZero38; unsigned long long nLimit; unsigned short nZero44;
    unsigned long long nZero48; int (*pfnZero)(); State_1408890D0* (*pfnOwner)(); State_1408890D0* (*pfnOwner2)();
    unsigned long long nZero68; __m128i tBlock70; __m128i tBlock80; unsigned long long nZero90;
    __forceinline State_1408890D0(int nSecondId,int nFirstId) : nId(nFirstId),nId2(nSecondId) {
        tBlock20=_mm_setzero_si128();
        nCount=0x6C;nZero38=0;nLimit=0x10000;nZero44=0;nZero48=0;
        pfnZero=sub_0000000140087430;
        pfnOwner=sub_00000001408890D0;pfnOwner2=sub_00000001408890D0;
        nZero68=0;tBlock70=_mm_set_epi64x(0,0);tBlock80=_mm_setzero_si128();nZero90=0;
    }
};
#pragma pack(pop)
// Returns the process-wide type-state singleton, initialized once with two type ids and its callbacks.
// 0x00000001408890D0
State_1408890D0* sub_00000001408890D0() { static State_1408890D0 s_State(sub_00000001405B9DB0(),sub_00000001405B9DB0()); return &s_State; }



```
