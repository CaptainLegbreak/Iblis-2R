typedef union __declspec(intrin_type) __declspec(align(16)) __m128i { int a[4]; } __m128i;
typedef union __declspec(intrin_type) __declspec(align(16)) __m128 { float a[4]; } __m128;
extern "C" __m128i _mm_setzero_si128();
extern "C" __m128 _mm_setzero_ps();
int sub_0000000140599DF0(); // 0x0000000140599DF0
int sub_0000000140087430(); // 0x0000000140087430
struct State_1405797E0;
State_1405797E0* sub_00000001405797E0();
struct Pair_1405797E0 { unsigned long long a,b; };
struct Range_1405797E0 : Pair_1405797E0 { void Set(Pair_1405797E0 p={}) { a=p.a; b=p.b; } };
struct State_1405797E0 {
    int nId,nId2; Range_1405797E0 tRange; int nZero; char pad1C[4]; __m128i tBlock20;
    unsigned long long nCount; unsigned int nZero38,nLimit,nZero40; unsigned short nZero44;
    unsigned long long nZero48; int (*pfnZero)(); State_1405797E0* (*pfnOwner)(); State_1405797E0* (*pfnOwner2)();
    unsigned long long nZero68; __m128 tBlock70; __m128i tBlock80; unsigned long long nZero90;
    __forceinline State_1405797E0(int nSecondId,int nFirstId) {
        nId=nFirstId; nId2=nSecondId;
        tRange.Set();
        nZero=0;
        tBlock20=_mm_setzero_si128();
        nCount=12;nZero38=0;nLimit=0x10000;nZero40=0;nZero44=0;nZero48=0;
        pfnZero=sub_0000000140087430;
        pfnOwner=sub_00000001405797E0;pfnOwner2=sub_00000001405797E0;
        nZero68=0;tBlock70=_mm_setzero_ps();tBlock80=_mm_setzero_si128();nZero90=0;
    }
};
// Returns the process-wide type-state singleton, initialized once with two type ids and its callbacks.
// 0x00000001405797E0
State_1405797E0* sub_00000001405797E0() { static State_1405797E0 s_State(sub_0000000140599DF0(),sub_0000000140599DF0()); return &s_State; }

