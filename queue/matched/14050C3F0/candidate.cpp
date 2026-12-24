// iblis: std:c++17
#include <new>
struct RefCount_1404D9940;
struct SharedPtr_1404D9940{void*pObject;RefCount_1404D9940*pRep;SharedPtr_1404D9940(){} void MoveFrom(SharedPtr_1404D9940&other){pObject=other.pObject;pRep=other.pRep;other.pObject=nullptr;other.pRep=nullptr;}};
struct Array_14050C580{SharedPtr_1404D9940*data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1;};
void sub_000000014050C580(Array_14050C580*,unsigned long long); // 0x000000014050C580
// Non-original typed move append preserving source-alias index through reserve.
// 0x000000014050C3F0
void sub_000000014050C3F0(Array_14050C580*self,SharedPtr_1404D9940*value){auto index=value-self->data;if(self->size==self->capacity)sub_000000014050C580(self,self->capacity+1);auto out=self->data+self->size;if(static_cast<unsigned long long>(index)<self->size)(new(out)SharedPtr_1404D9940)->MoveFrom(self->data[index]);else (new(out)SharedPtr_1404D9940)->MoveFrom(*value);++self->size;}

