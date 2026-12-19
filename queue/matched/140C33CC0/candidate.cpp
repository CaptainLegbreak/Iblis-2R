#include <intrin.h>
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Buffer_140C33CC0{void* data;long long size,capacity;~Buffer_140C33CC0(){if(capacity>=0){auto memory=data;sub_0000000140BB4BD0()->Free(memory);}}};
struct Control_140C33CC0{virtual void v0();virtual void v1();virtual void v2();virtual void Delete();long strong;volatile long weak;};
struct Weak_140C33CC0{void* data;Control_140C33CC0* control;~Weak_140C33CC0(){auto p=control;if(p&&_InterlockedExchangeAdd(&p->weak,-1)==1)p->Delete();}};
// non-original: inferred reverse-order member ownership from the actual destructor.
struct Object_140C33CC0{Weak_140C33CC0 weak;char gap10[8];Buffer_140C33CC0 first;char gap30[0x18];Buffer_140C33CC0 second;char gap60[0x40];Buffer_140C33CC0 third;};
// 0x0000000140C33CC0
void sub_0000000140C33CC0(Object_140C33CC0* self){self->~Object_140C33CC0();}
