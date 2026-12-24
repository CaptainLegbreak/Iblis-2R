// Default C++14 retains the observed virtual allocation load order.
#include <string.h>
struct IAllocator_415AEB00{virtual void Slot0();virtual void* Alloc(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Array_A2CEF0{unsigned short*data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};
// Non-original inferred virtual allocator and inferred capacity/ownership bitfields.
// 0x00000001409BA2E0
void sub_00000001409BA2E0(Array_A2CEF0*self,unsigned long long required){if(required>self->capacity){auto capacity=(self->capacity>>1)+self->capacity;if(capacity<required)capacity=required;self->capacity=capacity;auto a=sub_0000000140B3AC60();auto data=(unsigned short*)a->Alloc(capacity*2+2,16);auto count=self->size+1;if(count)memcpy(data,self->data,count*2);if(!self->notOwned){auto old=self->data;auto a=sub_0000000140B3AC60();a->Free(old);}self->data=data;self->notOwned=0;}}
