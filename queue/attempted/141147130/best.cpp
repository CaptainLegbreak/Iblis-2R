#include <intrin.h>
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Control{void**vtable;long strong,weak;};
inline void Release(Control*p){if(p&&_InterlockedExchangeAdd(&p->strong,-1)==1){reinterpret_cast<void(*)(Control*)>(p->vtable[2])(p);if(_InterlockedExchangeAdd(&p->weak,-1)==1)reinterpret_cast<void(*)(Control*)>(p->vtable[3])(p);}}
struct Owner{void*object0;Control*control0;void*data;unsigned long long count;long long capacity;char unknown[0x10];void*object1;Control*control1;};
// Inferred reverse member teardown of observed shared/array/shared ownership spans.
// 0x0000000141147130
void sub_0000000141147130(Owner*self){Release(self->control1);if(self->capacity>=0){auto data=self->data;sub_0000000140BB4BD0()->Free(data);}Release(self->control0);}
