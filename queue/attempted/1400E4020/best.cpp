#include <string.h>
using U64=unsigned long long;
struct Allocator{virtual void S0();virtual void*Allocate(U64,U64);virtual void S2();virtual void S3();virtual void Free(void*);};
struct Buffer{Allocator*allocator;char*data;unsigned size,capacity;void Reserve(unsigned);};
inline void Buffer::Reserve(unsigned required){if(required>capacity){unsigned next=capacity+(capacity>>1);if(next<required)next=required;if(next<8)next=8;auto fresh=static_cast<char*>(allocator->Allocate(next,1));U64 count=size;if(count)memcpy(fresh,data,count);allocator->Free(data);data=fresh;capacity=next;}}
// 0x1400E4020
void sub_00000001400E4020(Buffer*self,unsigned required){if(required<self->size){self->size=required;return;}if(required>self->capacity)self->Reserve(required);self->size=required;}
