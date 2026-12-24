using Free_00000001405A5060=void(*)(void*,int);
extern Free_00000001405A5060 g_0000000141CF8068; // 0x0000000141CF8068
void sub_0000000140771F10(void*,int); // 0x0000000140771F10
// iblis: differs the verified hook-compatible declaration includes memory and flags; fallback ignores flags.
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

extern void* g_00000001416C5DB8[];   // 0x00000001416C5DB8
extern void* g_00000001416C5DB0[];   // 0x00000001416C5DB0
extern void* g_00000001416C26B8[];   // 0x00000001416C26B8
extern void* vt_DerivedSecond_140F396C0[];   // 0x00000001416C0F58
extern const char g_0000000141645A60[];   // 0x0000000141645A60
extern char g_000000014162FB10[];   // 0x000000014162FB10

struct Member30_140E5A4E0
{
 char aData[8];
 ~Member30_140E5A4E0(); // 0x0000000140E86320
};
// non-original: volatile vptr fields model the compiler-written teardown stores.
struct BaseA_140EFC9A0{const void* volatile pVtbl;char pad8[0x10];~BaseA_140EFC9A0(){pVtbl=g_000000014162FB10;}};
struct BaseB_140EFC9A0{const void* volatile pVtbl;char pad8[0x10];~BaseB_140EFC9A0(){pVtbl=(char*)g_0000000141645A60;}};
struct Middle_140EFC9A0:BaseA_140EFC9A0,BaseB_140EFC9A0{Member30_140E5A4E0 member;~Middle_140EFC9A0(){BaseA_140EFC9A0::pVtbl=g_00000001416C26B8;BaseB_140EFC9A0::pVtbl=vt_DerivedSecond_140F396C0;}};
struct Shared_00000001405A5060{virtual void Destroy(int);long volatile nRefs;};
// non-original: the volatile pointer retains the observed read after vptr installation.
struct OwnedRef_140EFC9A0{Shared_00000001405A5060* volatile pRef;~OwnedRef_140EFC9A0(){auto p=pRef;if(p && _InterlockedExchangeAdd(&p->nRefs,-1)==1){p->Destroy(0);if(g_0000000141CF8068)g_0000000141CF8068(p,0);else sub_0000000140771F10(p,0);}}};
struct Object_140EFC9A0:Middle_140EFC9A0{char padding[120-0x38];OwnedRef_140EFC9A0 reference;~Object_140EFC9A0();};
// 0x0000000140EFC9A0
Object_140EFC9A0::~Object_140EFC9A0(){BaseA_140EFC9A0::pVtbl=g_00000001416C5DB8;BaseB_140EFC9A0::pVtbl=g_00000001416C5DB0;}

