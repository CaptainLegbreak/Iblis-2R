#include <intrin.h>
#include <cstdint>
union Tagged14005F1C0{unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
void sub_000000014094F860(void*); // 0x000000014094F860
void sub_000000014094EC60(void*); // 0x000000014094EC60
struct Control{void**vtable;long strong,weak;};
struct Owner{void*handle;void*object;Control*control;void*resource;char unknown[0x10];Tagged14005F1C0 callback;};
inline void Release(Control*p){if(p&&_InterlockedExchangeAdd(&p->strong,-1)==1){reinterpret_cast<void(*)(Control*)>(p->vtable[2])(p);long remaining=_InterlockedExchangeAdd(&p->weak,-1)-1;if(!remaining)reinterpret_cast<void(*)(Control*)>(p->vtable[3])(p);}}
// Inferred observed cleanup order; tagged callback extent beyond the first word is deliberately unspecified.
// 0x00000001409C8180
void sub_00000001409C8180(Owner*self){void*callback;if(self->callback.bHeap)callback=reinterpret_cast<void*>(self->callback.nValue&~1ull);else callback=&self->callback;if(callback){reinterpret_cast<void(*)(void*,int)>(*reinterpret_cast<void***>(callback)[0])(callback,0);sub_000000014005F1C0(&self->callback);}if(self->resource)sub_000000014094F860(self->resource);Release(self->control);if(self->handle)sub_000000014094EC60(self->handle);}
