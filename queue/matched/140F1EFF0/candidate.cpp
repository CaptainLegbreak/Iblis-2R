#include <intrin.h>
struct IAllocator{virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct DefaultAllocator{const void* pVtbl;};
extern const char g_000000014169B820[]; // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator; // 0x0000000141E3F448
extern IAllocator* g_pAllocator; // 0x0000000141E3F510
inline IAllocator* GetAllocator(){if(!g_pAllocator){g_DefaultAllocator.pVtbl=g_000000014169B820;g_pAllocator=reinterpret_cast<IAllocator*>(&g_DefaultAllocator);}return g_pAllocator;}
using Free_00000001405A5060=void(*)(void*,int);
extern Free_00000001405A5060 g_0000000141CF8068; // 0x0000000141CF8068
void sub_0000000140771F10(void**); // 0x0000000140771F10
extern const char g_00000001416CA2A0[]; // 0x00000001416CA2A0
struct Body{virtual void Destroy(int);volatile long refs;};
struct Ref{Body* p;~Ref(){auto body=p;if(body&&_InterlockedExchangeAdd(&body->refs,-1)==1){body->Destroy(0);if(g_0000000141CF8068)g_0000000141CF8068(body,0);else reinterpret_cast<Free_00000001405A5060>(sub_0000000140771F10)(body,0);}}};
struct Base{const void* vptr;char gap[0x10];~Base(){vptr=g_00000001416CA2A0;}};
struct Owner:Base{Ref held;Owner* DestroyAndDelete(unsigned);};
// non-original: inferred member/base destruction chain and Win64 pointer-only free fallback view retain observed zero flags without changing canonical declaration.
// 0x0000000140F1EFF0
Owner* Owner::DestroyAndDelete(unsigned flags){Owner* self=this;self->~Owner();if(flags&1)GetAllocator()->Free(self);return self;}

