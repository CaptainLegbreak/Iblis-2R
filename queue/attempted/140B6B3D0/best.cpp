#include <intrin.h>
// non-original: explicit memory phase between packed header zero stores.
#pragma pack(push,1)
struct Header_140B6B3D0{unsigned short version;unsigned char flags;unsigned long long zeroA,zeroB;volatile unsigned char zeroC;long long sentinel;void Reset(){zeroA=0;_ReadWriteBarrier();zeroB=0;zeroC=0;version=1;flags=0;sentinel=-1;}};
#pragma pack(pop)
struct Allocator_140B6B3D0{virtual void a();virtual void* Allocate(unsigned long long,unsigned long long);virtual void c();virtual void d();virtual void Free(void*);};
struct System_140B6B3D0{Allocator_140B6B3D0* allocator;};
struct Object_140B6B3D0{System_140B6B3D0* system;char gap[0x20];char* begin;char* current;char* end;};
void sub_0000000140B6B480(Object_140B6B3D0*); // 0x0000000140B6B480
// Inferred reusable framed buffer; packed28B header layout follows observed unaligned stores.
// 0x0000000140B6B3D0
void sub_0000000140B6B3D0(Object_140B6B3D0* self){if((unsigned)((unsigned long long)self->end-(unsigned long long)self->begin)<0x10000C){self->system->allocator->Free(self->begin);self->begin=nullptr;self->current=nullptr;self->end=nullptr;}auto data=self->begin;if(!data){data=(char*)self->system->allocator->Allocate(0x10000C,16);self->begin=data;self->current=data+28;self->end=data+0x10000C;}auto header=(Header_140B6B3D0*)data;header->Reset();sub_0000000140B6B480(self);}


