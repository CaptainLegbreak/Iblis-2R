#include <string.h>
#include <emmintrin.h>
using U64=unsigned long long;
struct Block{char bytes[16];};using BlockA=__m128i;
extern unsigned char g_141F79BD0; // 0x141F79BD0
extern U64 g_0000000141F79BD8; // 0x141F79BD8
extern BlockA g_141F79BE0; // 0x141F79BE0
extern int g_141F79BF0; // 0x141F79BF0
extern U64 g_0000000141F79BF8; // 0x141F79BF8
extern BlockA g_141F79C00; // 0x141F79C00
extern int g_141F79C10; // 0x141F79C10
extern U64 g_0000000141F79C18; // 0x141F79C18
extern BlockA g_141F79C20; // 0x141F79C20
extern int g_141F79C30; // 0x141F79C30
extern U64 g_141F79C38; // 0x141F79C38
extern BlockA g_0000000141F79C40; // 0x141F79C40
extern U64 g_141F79C50; // 0x141F79C50
extern unsigned char g_141F79C58; // 0x141F79C58
extern void* g_141F79C60; // 0x141F79C60
extern void* g_141F79C68; // 0x141F79C68
extern void* g_141F79C70; // 0x141F79C70
extern unsigned char g_141F79C78; // 0x141F79C78
extern U64 g_141F79C80; // 0x141F79C80
extern U64 g_141F79C88; // 0x141F79C88
extern int g_141F79CB8; // 0x141F79CB8
extern char* g_0000000141F79CC0; // 0x141F79CC0
extern U64 g_141F79CC8; // 0x141F79CC8
extern U64 g_141F79CD0; // 0x141F79CD0
extern int g_141F79CE8; // 0x141F79CE8
extern U64 g_141F79CEC; // 0x141F79CEC
extern int g_141F79CF4; // 0x141F79CF4
extern unsigned char g_141F79CF8; // 0x141F79CF8
extern float g_141F79CFC; // 0x141F79CFC
extern int g_141F7B140; // 0x141F7B140
extern int g_141F7B144; // 0x141F7B144
extern int g_141F7B148; // 0x141F7B148
extern U64 g_141F7B14C; // 0x141F7B14C
extern unsigned short g_141F7B154; // 0x141F7B154
extern unsigned char g_141F7B156; // 0x141F7B156
extern int g_141F7B158; // 0x141F7B158
extern Block g_141F7B15C; // 0x141F7B15C
extern Block g_141F7B16C; // 0x141F7B16C
extern char g_141F79CD8[16]; // 0x141F79CD8
extern "C" int __cdecl atexit(void(__cdecl*)());
void sub_00000001415AE9B0(); // 0x1415AE9B0
// non-original partial field-symbol/integer16B zero-transfer views bind only observed existing global fields; no presumed enclosing extent or added storage. Initializer token represents guarded construction and retains the observed actual atexit thunk.
struct Initializer{__forceinline Initializer(){
g_141F79BD0=0;g_0000000141F79BD8=0;g_141F79CFC=0.f;
g_141F79C68=&g_141F79C60;g_141F79C70=&g_141F79C60;
g_0000000141F79CC0=g_141F79CD8;g_141F79CD0=0x800000000000000full;
g_141F79BE0=_mm_setzero_si128();g_141F79BF0=-1;g_0000000141F79BF8=0;g_141F79C00=_mm_setzero_si128();g_141F79C10=0;g_0000000141F79C18=0;g_141F79C20=_mm_setzero_si128();g_141F79C30=0;g_141F79C38=0;g_0000000141F79C40=_mm_setzero_si128();g_141F79C50=0;g_141F79C58=0;g_141F79C60=nullptr;g_141F79C78=0;g_141F79C80=0;g_141F79C88=0;g_141F79CB8=10;g_141F79CC8=0;g_141F79CD8[0]=0;
g_141F7B148=1;g_141F7B14C=1;g_141F7B140=0x630000;g_141F7B144=0x3e70000;g_141F79CEC=0;g_141F79CE8=0;g_141F79CF4=0x10000;g_141F79CF8=1;g_141F7B154=0;g_141F7B156=0;g_141F7B158=0;_mm_storeu_ps(reinterpret_cast<float*>(&g_141F7B15C),_mm_setzero_ps());_mm_storeu_ps(reinterpret_cast<float*>(&g_141F7B16C),_mm_setzero_ps());atexit(sub_00000001415AE9B0);}};
// 0x1400AF7B0
void*sub_00000001400AF7B0(){static Initializer initialize;return &g_141F79BD0;}

