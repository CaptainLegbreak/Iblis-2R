#include <intrin.h>
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Control{void**vtable;long strong,weak;};struct Entry{unsigned long long before[2];Control*control;unsigned long long after[3];};struct Array{Entry*data;unsigned long long count;long long capacity;};
inline void Destroy(Entry*first,Entry*last){for(;first!=last;++first){auto p=first->control;if(p&&_InterlockedExchangeAdd(&p->strong,-1)==1){reinterpret_cast<void(*)(Control*)>(p->vtable[2])(p);if(_InterlockedExchangeAdd(&p->weak,-1)==1)reinterpret_cast<void(*)(Control*)>(p->vtable[3])(p);}}}
// Releases the shared pointer (control block at +0x10) of each 0x30-byte entry, then frees the owned storage.
// 0x00000001404C4A40
void sub_00000001404C4A40(Array*self){Destroy(self->data,self->data+self->count);if(self->capacity>=0){auto data=self->data;sub_0000000140B3AC60()->Free(data);self->data=nullptr;}}
