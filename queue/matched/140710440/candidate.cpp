// iblis: std:c++17
struct IAllocator_415AEB00{virtual void Slot0();virtual void* Alloc(unsigned long long,unsigned);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
using FreeHook_1406FD790=void(*)(void*);
extern FreeHook_1406FD790 g_0000000141E09438; // 0x0000000141E09438
using AllocHook_1406FD840=void*(*)(int,int,const char*,int,const char*);
extern AllocHook_1406FD840 g_0000000141E09430; // 0x0000000141E09430
struct Array{void* data;int capacity,size;};
// 0x0000000140710440
void sub_0000000140710440(Array* self,int size){self->size=size;if(self->capacity<size){auto freeFunction=g_0000000141E09438;auto data=self->data;self->capacity=size;if(freeFunction)freeFunction(data);else sub_0000000140B3AC60()->Free(data);int bytes=static_cast<int>(static_cast<unsigned>(self->capacity)*0x1B0u);if(g_0000000141E09430)self->data=g_0000000141E09430(bytes,16,"",0,"");else self->data=sub_0000000140B3AC60()->Alloc(static_cast<long long>(bytes),16);}}

