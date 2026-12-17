
## 2r-lanes0406-esk (esk), 2026-12-17 13:05:16

Original-image compatibility: mandatory guarded runner, original88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c;105 missing/recovered pages excluded. Fixed toolchain, no game/direct compiler/protection work.

4 fresh compiles. Baseline530, integer bit-pattern1.0 initialization516; actual Config constructor and direct unaligned scalar-field stores inert516. Native leaf511, matcher reports ours ends516 while original continues; no numeric score/best source created. Full scalar initialization phase and subsequent global defaults copy retained, including initial writes overwritten by default snapshot, observed160B prefix and individual aligned16B/byte/DWORD/tail blocks. Native uses RCXself/EAXzero and late global LEA, ours RDXself/ECXzero and early LEA plus AX100 word store. Declared unaligned field views explicitly labelled; no global value reads needed. Not solely a function extent/tool blocker; clear source layout differences remain. Complete current C++ embedded below for handoff because best.cpp is absent.

```cpp
#include <string.h>
#include <xmmintrin.h>
template<class T> inline void Put_14009A9A0(char* p,unsigned n,T v){*reinterpret_cast<T __unaligned*>(p+n)=v;}
extern char g_0000000141A883D0[160]; // 0x0000000141A883D0
extern __declspec(align(16)) float g_141A88480[4]; // 0x0000000141A88480
extern __declspec(align(16)) float g_141A88490[4]; // 0x0000000141A88490
extern unsigned char g_0000000141A884A0; // 0x0000000141A884A0
extern unsigned char g_0000000141A884A1; // 0x0000000141A884A1
extern unsigned g_0000000141A884A4; // 0x0000000141A884A4
extern float g_141A884A8[4]; // 0x0000000141A884A8
extern float g_141A884B8[4]; // 0x0000000141A884B8
extern float g_141A884C8[4]; // 0x0000000141A884C8
extern float g_141A884D8[4]; // 0x0000000141A884D8
extern float g_141A884E8[4]; // 0x0000000141A884E8
extern float g_141A884F8[4]; // 0x0000000141A884F8
extern unsigned char g_0000000141EBE4B7; // 0x0000000141EBE4B7
// non-original: scalar physical-field views preserve observed widths without asserting unknown configuration member identities.
struct Config_14009A9A0 {char bytes[0x148];Config_14009A9A0();};
// 0x000000014009A9A0
Config_14009A9A0::Config_14009A9A0(){char* self=(char*)this;
 Put_14009A9A0(self,48,0x3f800000u);
 Put_14009A9A0(self,44,0u);
 Put_14009A9A0(self,60,0u);
 Put_14009A9A0(self,70,(unsigned char)0);
 Put_14009A9A0(self,72,0u);
 Put_14009A9A0(self,76,(unsigned char)0);
 Put_14009A9A0(self,0,0u);
 Put_14009A9A0(self,52,0x3f800000ull);
 Put_14009A9A0(self,64,0xffffffffu);
 *reinterpret_cast<unsigned short*>(self+68)=0x100;
 Put_14009A9A0(self,4,12u);
 Put_14009A9A0(self,8,255u);
 Put_14009A9A0(self,12,255u);
 Put_14009A9A0(self,16,255u);
 Put_14009A9A0(self,20,255u);
 Put_14009A9A0(self,24,255u);
 Put_14009A9A0(self,28,255u);
 Put_14009A9A0(self,32,255u);
 Put_14009A9A0(self,36,255ull);
 _mm_storeu_ps((float*)(self+0x58),_mm_setzero_ps());_mm_storeu_ps((float*)(self+0x68),_mm_setzero_ps());
 Put_14009A9A0(self,80,0ull);
 Put_14009A9A0(self,120,0ull);
 Put_14009A9A0(self,128,0u);
 Put_14009A9A0(self,140,0ull);
 Put_14009A9A0(self,156,0ull);
 Put_14009A9A0(self,132,200ull);
 Put_14009A9A0(self,148,255ull);
 Put_14009A9A0(self,180,0ull);
 Put_14009A9A0(self,188,0ull);
 Put_14009A9A0(self,196,0ull);
 Put_14009A9A0(self,204,0u);
 Put_14009A9A0(self,172,8ull);
 Put_14009A9A0(self,164,1u);
 Put_14009A9A0(self,168,2u);
 Put_14009A9A0(self,312,(unsigned char)1);
 Put_14009A9A0(self,316,0ull);
 memcpy(self,g_0000000141A883D0,160);
 _mm_storeu_ps((float*)(self+176),_mm_load_ps(g_141A88480));
 _mm_storeu_ps((float*)(self+192),_mm_load_ps(g_141A88490));
 Put_14009A9A0(self,0xd0,g_0000000141A884A0);Put_14009A9A0(self,0xd1,g_0000000141A884A1);Put_14009A9A0(self,0xd4,g_0000000141A884A4);
 _mm_storeu_ps((float*)(self+216),_mm_loadu_ps(g_141A884A8));
 _mm_storeu_ps((float*)(self+232),_mm_loadu_ps(g_141A884B8));
 _mm_storeu_ps((float*)(self+248),_mm_loadu_ps(g_141A884C8));
 _mm_storeu_ps((float*)(self+264),_mm_loadu_ps(g_141A884D8));
 _mm_storeu_ps((float*)(self+280),_mm_loadu_ps(g_141A884E8));
 _mm_storeu_ps((float*)(self+296),_mm_loadu_ps(g_141A884F8));
 Put_14009A9A0(self,0x144,(unsigned char)(g_0000000141EBE4B7!=0));
}

```
