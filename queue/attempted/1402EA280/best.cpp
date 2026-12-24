// iblis: std:c++17
#include "D2Assert.h"
struct IAllocator_415AEB00 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Buffer1402EAA90 {void* pData;long long nSize,nCapacity;};
void sub_00000001402EAA90(Buffer1402EAA90*,Buffer1402EAA90*); // 0x00000001402EAA90
struct Array {Buffer1402EAA90* data;unsigned long long size;long long capacity;
 void Clear(){sub_00000001402EAA90(data,data+size);size=0;}
 void Shrink(){if((static_cast<unsigned long long>(capacity)&0x7fffffffffffffffull)>size&&capacity>=0){auto old=data;sub_0000000140B3AC60()->Free(old);capacity&=static_cast<long long>(0x8000000000000000ull);data=nullptr;}}
};
struct Object {char pad[0x2b0];Array array;char gap[0x510-0x2c8];unsigned flags;};
// 0x00000001402EA280
void sub_00000001402EA280(Object* o){D2_ASSERT(o);o->array.Clear();o->array.Shrink();o->flags&=~16u;}

