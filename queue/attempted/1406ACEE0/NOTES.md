
## 2r-lanes0406-esk (esk), 2026-12-16 22:36:53

Presence registry static initializer382 B. Guarded referenced strings proven OnlineButton/Offline. Entry-array baseline383 normalized, explicit packed first code/index pair376, split field symbols381 integerSIMD, float stores379, combined memcpy12/cast-zero378, set_epi64x first zero380. Native has distinct XMM0 zero, XMM1 preserved zero, then XMM0 reused zero; ours float/integer zero SSA and literal-hoist scheduling differ. Volatile scalar views379 inert, volatile vector assignment compile error fixed by reverting vector writes. Forceinline ctor inert. No EQUAL/unwind claim; normalizer only used officially by match, no tool modifications. Non-original explicit field/SIMD views labelled.

Original-image compatibility provenance: mandatory guarded runner, original image SHA256 88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; recovered105-page ranges excluded. No game execution or direct compiler.

```cpp
#include <emmintrin.h>
#include <string.h>
extern "C" int atexit(void(*)());
void sub_00000001415B8430(); // 0x00000001415B8430
struct Buffer_1406ACEE0 {void* data;unsigned long long count,capacity;};
extern __declspec(align(16)) char g_0000000142062AB0[];
extern char g_0000000142062AB0[]; // 0x0000000142062AB0
extern Buffer_1406ACEE0 g_0000000142062AD0; // 0x0000000142062AD0
extern char g_0000000142062AE8[]; // 0x0000000142062AE8
extern void* g_0000000142064068; // 0x0000000142064068
extern unsigned long long g_0000000142064070; // 0x0000000142064070
extern unsigned long long g_0000000142064078; // 0x0000000142064078
extern char g_0000000142064080[16]; // 0x0000000142064080
extern unsigned g_0000000142064088; // 0x0000000142064088
extern char g_000000014206408C; // 0x000000014206408C
extern unsigned g_0000000142064090; // 0x0000000142064090
extern unsigned g_0000000142064094; // 0x0000000142064094
extern char g_0000000142064098[16]; // 0x0000000142064098
extern char g_000000014206409C; // 0x000000014206409C
extern unsigned g_00000001420640A8; // 0x00000001420640A8
extern unsigned g_00000001420640AC; // 0x00000001420640AC
extern char g_00000001420640B0[16]; // 0x00000001420640B0
extern char g_00000001420640B4; // 0x00000001420640B4
extern unsigned g_00000001420640C0; // 0x00000001420640C0
extern unsigned g_00000001420640C4; // 0x00000001420640C4
extern char g_00000001420640C8[16]; // 0x00000001420640C8
extern unsigned short g_00000001420640CC; // 0x00000001420640CC
extern char g_00000001420640CE; // 0x00000001420640CE
extern char g_00000001420640CF; // 0x00000001420640CF
extern unsigned g_0000000141735D88; // 0x0000000141735D88
extern unsigned g_0000000141744750; // 0x0000000141744750
extern unsigned short g_0000000141744754; // 0x0000000141744754
extern char g_0000000141744756; // 0x0000000141744756
struct Initializer_1406ACEE0 {Initializer_1406ACEE0(){
g_0000000142064078=3;g_0000000142062AD0.count=0;
_mm_storeu_ps((float*)g_0000000142064080,_mm_setzero_ps());
g_0000000142064068=nullptr;
_mm_store_si128((__m128i*)g_0000000142062AB0,_mm_setzero_si128());
g_0000000142062AD0.data=g_0000000142062AE8;g_0000000142062AD0.capacity=0x8000000000000010ull;
g_0000000142064088=g_0000000141735D88;_mm_store_sd((double*)g_0000000142064080,_mm_load_sd((const double*)"OnlineButton"));
_mm_storeu_ps((float*)g_00000001420640C8,_mm_setzero_ps());
*(unsigned*)g_00000001420640C8=g_0000000141744750;
_mm_storeu_ps((float*)g_0000000142064098,_mm_setzero_ps());g_00000001420640CC=g_0000000141744754;
g_00000001420640CE=g_0000000141744756;
_mm_storeu_ps((float*)g_00000001420640B0,_mm_setzero_ps());
_mm_store_si128((__m128i*)(g_0000000142062AB0+16),_mm_setzero_si128());
g_0000000142064070=0;g_000000014206408C=0;g_0000000142064090=2;g_0000000142064094=1;
memcpy(g_0000000142064098,"Busy",4);g_000000014206409C=0;g_00000001420640A8=1;g_00000001420640AC=2;
memcpy(g_00000001420640B0,"Away",4);g_00000001420640B4=0;g_00000001420640C0=0;g_00000001420640C4=3;g_00000001420640CF=0;
atexit(sub_00000001415B8430);}};
// Non-original explicit SIMD/field views mirror the observed presence registry initialization.
// 0x00000001406ACEE0
void* sub_00000001406ACEE0(){static Initializer_1406ACEE0 initialized;return g_0000000142062AB0;}

```
