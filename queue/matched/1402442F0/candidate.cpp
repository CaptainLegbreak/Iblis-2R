// iblis: std:c++17
#include <new>
#include <cstring>
struct Grid{void* unknown0;void* unknown8;unsigned char width,height;char gap[6];void** items;};
struct Array{Grid* data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};
struct IAllocator_415AEB00{virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
// Non-original generic container view grounded in caller INVENTORY_GetGrid, D2MOO D2Inventory.cpp732; retail Grid32B.
inline void Erase(Array* self,Grid* first,Grid* last){if(first!=last){auto end=self->data+self->size;auto count=end-last;memcpy(first,last,count*sizeof(Grid));self->size=first+count-self->data;}}
inline void Reserve(Array* self,unsigned long long size){if(size>self->capacity){auto capacity=self->capacity+self->capacity/2;if(capacity<size)capacity=size;self->capacity=capacity;auto data=(Grid*)sub_0000000140B3AC60()->Allocate(capacity*sizeof(Grid),16);auto output=data;for(auto source=self->data,end=source+self->size;source!=end;++source,++output)new(output)Grid(*source);auto old=self->data;if(!self->notOwned)sub_0000000140B3AC60()->Free(old);self->data=data;self->notOwned=0;}}
// 0x00000001402442F0
void sub_00000001402442F0(Array* self,unsigned long long size){if(size<self->size)Erase(self,self->data+size,self->data+self->size);else if(size>self->size){Reserve(self,size);for(auto first=self->data+self->size,last=self->data+size;first!=last;++first)new(first)Grid();self->size=size;}}

