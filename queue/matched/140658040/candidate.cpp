#include "D2R/Allocator.h"
struct IAllocator_415AEB00 {virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Buffer_140658040 {void* data;long long count,capacity;~Buffer_140658040(){if(capacity>=0){auto memory=data;sub_0000000140BB4BD0()->Free(memory);}}};
struct Object_140658040 {char header[0x10];Buffer_140658040 first;char gap[0x68-0x28];Buffer_140658040 second;char tail[0x188-0x80];bool active;~Object_140658040(){active=false;}};
// non-original: inferred deleting-destructor view with actual allocator boundary.
// 0x0000000140658040
Object_140658040* sub_0000000140658040(Object_140658040* self,unsigned flags){self->~Object_140658040();if(flags&1)GetAllocator()->Free(self);return self;}
