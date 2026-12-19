// iblis: std:c++17
struct IAllocator_415AEB00{virtual void Slot0();virtual void* Alloc(unsigned long long,unsigned);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
using FreeFunction=void(*)(void*);
extern FreeFunction g_0000000141EF86A0; // 0x0000000141EF86A0
using AllocFunction=void*(*)(int,int,const char*,int,const char*);
extern AllocFunction g_0000000141EF8698; // 0x0000000141EF8698
extern const char g_00000001415F6C40[]; // 0x00000001415F6C40
struct Array{void* data;int capacity,size;};
// 0x0000000140780140
void sub_0000000140780140(Array* self,int size){self->size=size;if(self->capacity<size){auto freeFunction=g_0000000141EF86A0;auto data=self->data;self->capacity=size;if(freeFunction)freeFunction(data);else sub_0000000140BB4BD0()->Free(data);int bytes=static_cast<int>(static_cast<unsigned>(self->capacity)*0x1B0u);if(g_0000000141EF8698)self->data=g_0000000141EF8698(bytes,16,g_00000001415F6C40,0,g_00000001415F6C40);else self->data=sub_0000000140BB4BD0()->Alloc(static_cast<long long>(bytes),16);}}


