#include <string.h>
#include <emmintrin.h>
using U64=unsigned long long;
struct Block{char bytes[16];};using BlockA=__m128i;
extern unsigned char g_141E8A7C0; // 0x141E8A7C0
extern U64 g_0000000141E8A7C8; // 0x141E8A7C8
extern BlockA g_141E8A7D0; // 0x141E8A7D0
extern int g_141E8A7E0; // 0x141E8A7E0
extern U64 g_0000000141E8A7E8; // 0x141E8A7E8
extern BlockA g_141E8A7F0; // 0x141E8A7F0
extern int g_141E8A800; // 0x141E8A800
extern U64 g_0000000141E8A808; // 0x141E8A808
extern BlockA g_141E8A810; // 0x141E8A810
extern int g_141E8A820; // 0x141E8A820
extern U64 g_141E8A828; // 0x141E8A828
extern BlockA g_0000000141E8A830; // 0x141E8A830
extern U64 g_141E8A840; // 0x141E8A840
extern unsigned char g_141E8A848; // 0x141E8A848
extern void* g_141E8A850; // 0x141E8A850
extern void* g_141E8A858; // 0x141E8A858
extern void* g_141E8A860; // 0x141E8A860
extern unsigned char g_141E8A868; // 0x141E8A868
extern U64 g_141E8A870; // 0x141E8A870
extern U64 g_141E8A878; // 0x141E8A878
extern int g_141E8A8A8; // 0x141E8A8A8
extern char* g_0000000141E8A8B0; // 0x141E8A8B0
extern U64 g_141E8A8B8; // 0x141E8A8B8
extern U64 g_141E8A8C0; // 0x141E8A8C0
extern int g_141E8A8D8; // 0x141E8A8D8
extern U64 g_141E8A8DC; // 0x141E8A8DC
extern int g_141E8A8E4; // 0x141E8A8E4
extern unsigned char g_141E8A8E8; // 0x141E8A8E8
extern float g_141E8A8EC; // 0x141E8A8EC
extern int g_141E8BD30; // 0x141E8BD30
extern int g_141E8BD34; // 0x141E8BD34
extern int g_141E8BD38; // 0x141E8BD38
extern U64 g_141E8BD3C; // 0x141E8BD3C
extern unsigned short g_141E8BD44; // 0x141E8BD44
extern unsigned char g_141E8BD46; // 0x141E8BD46
extern int g_141E8BD48; // 0x141E8BD48
extern Block g_141E8BD4C; // 0x141E8BD4C
extern Block g_141E8BD5C; // 0x141E8BD5C
extern char g_141E8A8C8[16]; // 0x141E8A8C8
extern "C" int __cdecl atexit(void(__cdecl*)());
void sub_00000001415202B0(); // 0x1415202B0
// non-original partial field-symbol/integer16B zero-transfer views bind only observed existing global fields; no presumed enclosing extent or added storage. Initializer token represents guarded construction and retains the observed actual atexit thunk.
struct Initializer{__forceinline Initializer(){
g_141E8A7C0=0;g_0000000141E8A7C8=0;g_141E8A8EC=0.f;
g_141E8A858=&g_141E8A850;g_141E8A860=&g_141E8A850;
g_0000000141E8A8B0=g_141E8A8C8;g_141E8A8C0=0x800000000000000full;
g_141E8A7D0=_mm_setzero_si128();g_141E8A7E0=-1;g_0000000141E8A7E8=0;g_141E8A7F0=_mm_setzero_si128();g_141E8A800=0;g_0000000141E8A808=0;g_141E8A810=_mm_setzero_si128();g_141E8A820=0;g_141E8A828=0;g_0000000141E8A830=_mm_setzero_si128();g_141E8A840=0;g_141E8A848=0;g_141E8A850=nullptr;g_141E8A868=0;g_141E8A870=0;g_141E8A878=0;g_141E8A8A8=10;g_141E8A8B8=0;g_141E8A8C8[0]=0;
g_141E8BD38=1;g_141E8BD3C=1;g_141E8BD30=0x630000;g_141E8BD34=0x3e70000;g_141E8A8DC=0;g_141E8A8D8=0;g_141E8A8E4=0x10000;g_141E8A8E8=1;g_141E8BD44=0;g_141E8BD46=0;g_141E8BD48=0;_mm_storeu_ps(reinterpret_cast<float*>(&g_141E8BD4C),_mm_setzero_ps());_mm_storeu_ps(reinterpret_cast<float*>(&g_141E8BD5C),_mm_setzero_ps());atexit(sub_00000001415202B0);}};
// 0x14009E9A0
void*sub_000000014009E9A0(){static Initializer initialize;return &g_141E8A7C0;}

