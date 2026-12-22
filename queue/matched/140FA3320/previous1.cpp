#include <intrin.h>
struct IAllocator{virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct DefaultAllocator{const void* pVtbl;};
extern const char g_0000000141788AB8[]; // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8; // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780; // 0x0000000141F2E780
inline IAllocator* GetAllocator(){if(!g_0000000141F2E780){g_0000000141F2E6B8.pVtbl=g_0000000141788AB8;g_0000000141F2E780=reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);}return g_0000000141F2E780;}
using Free_0000000140614050=void(*)(void*,int);
extern Free_0000000140614050 g_0000000141DE7278; // 0x0000000141DE7278
void sub_00000001407E3030(void**); // 0x00000001407E3030
extern const char g_00000001417B77D8[]; // 0x00000001417B77D8
struct Body{virtual void Destroy(int);volatile long refs;};
struct Ref{Body* p;~Ref(){auto body=p;if(body&&_InterlockedExchangeAdd(&body->refs,-1)==1){body->Destroy(0);if(g_0000000141DE7278)g_0000000141DE7278(body,0);else reinterpret_cast<Free_0000000140614050>(sub_00000001407E3030)(body,0);}}};
struct Base{const void* vptr;char gap[0x10];~Base(){vptr=g_00000001417B77D8;}};
struct Owner:Base{Ref held;Owner* DestroyAndDelete(unsigned);};
// non-original: inferred member/base destruction chain and Win64 pointer-only free fallback view retain observed zero flags without changing canonical declaration.
// 0x0000000140FA3320
Owner* Owner::DestroyAndDelete(unsigned flags){Owner* self=this;self->~Owner();if(flags&1)GetAllocator()->Free(self);return self;}

