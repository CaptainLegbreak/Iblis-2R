using Free_0000000140614050=void(*)(void*,int);
extern Free_0000000140614050 g_0000000141DE7278; // 0x0000000141DE7278
void sub_00000001407E3030(void*,int); // 0x00000001407E3030
// iblis: differs the verified hook-compatible declaration includes memory and flags; fallback ignores flags.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

extern void* g_00000001417B6D80[];   // 0x00000001417B6D80
extern void* g_00000001417B6DA0[];   // 0x00000001417B6DA0
extern void* g_00000001417AFCB8[];   // 0x00000001417AFCB8
extern void* vt_DerivedSecond_140FBD990[];   // 0x00000001417AE598
extern const char g_00000001417320E0[];   // 0x00000001417320E0
extern char g_000000014171B3F0[];   // 0x000000014171B3F0

struct Member30_140EDE7B0
{
 char aData[8];
 ~Member30_140EDE7B0(); // 0x0000000140F0A650
};
// non-original: volatile vptr fields model the compiler-written teardown stores.
struct BaseA_140FA1050{const void* volatile pVtbl;char pad8[0x10];~BaseA_140FA1050(){pVtbl=g_000000014171B3F0;}};
struct BaseB_140FA1050{const void* volatile pVtbl;char pad8[0x10];~BaseB_140FA1050(){pVtbl=(char*)g_00000001417320E0;}};
struct Middle_140FA1050:BaseA_140FA1050,BaseB_140FA1050{Member30_140EDE7B0 member;~Middle_140FA1050(){BaseA_140FA1050::pVtbl=g_00000001417AFCB8;BaseB_140FA1050::pVtbl=vt_DerivedSecond_140FBD990;}};
struct Shared_0000000140614050{virtual void Destroy(int);long volatile nRefs;};
// non-original: the volatile pointer retains the observed read after vptr installation.
struct OwnedRef_140FA1050{Shared_0000000140614050* volatile pRef;~OwnedRef_140FA1050(){auto p=pRef;if(p && _InterlockedExchangeAdd(&p->nRefs,-1)==1){p->Destroy(0);if(g_0000000141DE7278)g_0000000141DE7278(p,0);else sub_00000001407E3030(p,0);}}};
struct Object_140FA1050:Middle_140FA1050{char padding[96-0x38];OwnedRef_140FA1050 reference;~Object_140FA1050();};
// 0x0000000140FA1050
Object_140FA1050::~Object_140FA1050(){BaseA_140FA1050::pVtbl=g_00000001417B6D80;BaseB_140FA1050::pVtbl=g_00000001417B6DA0;}

