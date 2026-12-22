// iblis: std:c++17
#include <new>
struct RefCount_140548190;
struct SharedPtr_140548190{void*pObject;RefCount_140548190*pRep;SharedPtr_140548190(){} void MoveFrom(SharedPtr_140548190&other){pObject=other.pObject;pRep=other.pRep;other.pObject=nullptr;other.pRep=nullptr;}};
struct Array_14057AF90{SharedPtr_140548190*data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};
void sub_000000014057AF90(Array_14057AF90*,unsigned long long); // 0x000000014057AF90
// Non-original typed move append preserving source-alias index through reserve.
// 0x000000014057AE00
void sub_000000014057AE00(Array_14057AF90*self,SharedPtr_140548190*value){auto index=value-self->data;if(self->size==self->capacity)sub_000000014057AF90(self,self->capacity+1);auto out=self->data+self->size;if(static_cast<unsigned long long>(index)<self->size)(new(out)SharedPtr_140548190)->MoveFrom(self->data[index]);else (new(out)SharedPtr_140548190)->MoveFrom(*value);++self->size;}

