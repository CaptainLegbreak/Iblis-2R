#include "D2R/Allocator.h"
struct IAllocator_415AEB00 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Buffer_1405E8700 {void* data;long long count,capacity;~Buffer_1405E8700(){if(capacity>=0){auto memory=data;sub_0000000140B3AC60()->Free(memory);}}};
struct Object_1405E8700 {char header[0x10];Buffer_1405E8700 first;char gap[0x68-0x28];Buffer_1405E8700 second;char tail[0x188-0x80];bool active;~Object_1405E8700(){active=false;}};
// non-original: inferred deleting-destructor view with actual allocator boundary.
// 0x00000001405E8700
Object_1405E8700* sub_00000001405E8700(Object_1405E8700* self,unsigned flags){self->~Object_1405E8700();if(flags&1)GetAllocator()->Free(self);return self;}
