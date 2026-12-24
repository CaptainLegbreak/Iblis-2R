// iblis: std:c++17
#include <new>
struct RefCount_1404D9940;
struct SharedPtr_1404D9940{void*pObject;RefCount_1404D9940*pRep;SharedPtr_1404D9940(SharedPtr_1404D9940&&other):pObject(other.pObject),pRep(other.pRep){other.pObject=nullptr;other.pRep=nullptr;}~SharedPtr_1404D9940();};
void sub_00000001404D9940(SharedPtr_1404D9940*,SharedPtr_1404D9940*); // 0x00000001404D9940
struct IAllocator_415AEB00;
IAllocator_415AEB00*sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Allocator_70DF20{virtual void Slot0();virtual void*Allocate(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct Array_70DF20{SharedPtr_1404D9940*data;unsigned long long size;unsigned long long capacity:63;unsigned long long notOwned:1; SharedPtr_1404D9940&operator[](unsigned long long index){return data[index];}};
inline void Reserve_70DF20(Array_70DF20*p,unsigned long long required){if(required>p->capacity){auto capacity=(p->capacity>>1)+p->capacity;if(capacity<required)capacity=required;p->capacity=capacity;auto allocator=(Allocator_70DF20*)sub_0000000140B3AC60();auto data=(SharedPtr_1404D9940*)allocator->Allocate(capacity*16,16);auto out=data;auto first=p->data;auto last=first+p->size;while(first!=last){new(out)SharedPtr_1404D9940(static_cast<SharedPtr_1404D9940&&>(*first));++first;++out;}sub_00000001404D9940(p->data,p->data+p->size);if(!p->notOwned){auto old=p->data;((Allocator_70DF20*)sub_0000000140B3AC60())->Free(old);}p->notOwned=0;p->data=data;}}
// Non-original shared-pointer array append, actual16B move clears both source fields. Native signed integer alias-index view is explicit, avoiding unrelated pointer subtraction.
// 0x000000014069E220
void sub_000000014069E220(Array_70DF20*p,SharedPtr_1404D9940*source){auto index=(unsigned long long)((long long)((unsigned long long)source-(unsigned long long)p->data)>>4);auto capacity=p->capacity;if(p->size==capacity)Reserve_70DF20(p,capacity+1);auto out=p->data+p->size;if(index<p->size)new(out)SharedPtr_1404D9940(static_cast<SharedPtr_1404D9940&&>((*p)[index]));else new(out)SharedPtr_1404D9940(static_cast<SharedPtr_1404D9940&&>(*source));++p->size;}


