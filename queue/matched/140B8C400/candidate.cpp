#include <intrin.h>
struct Pools;
Pools* sub_0000000140750C80(); // 0x0000000140750C80
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
// Non-original demonstrated resource, allocator and owner prefix views.
struct Resource_C06F40{virtual void Destroy(int);char pad8[0x20];volatile short refs;};
struct Allocator_C06F40{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct Owner_C06F40{char pad0[0x30];void* firstData;unsigned long long firstSize;long long firstCapacity;char pad48[0x38];void* secondData;unsigned long long secondSize;long long secondCapacity;char pad98[0x40];bool ownsSecond;char padD9[7];Resource_C06F40* resource;bool ownsResource;};
// Non-original compiler sequencing barriers preserve flag-clear publication before testing the following resource; they emit no instructions.
// Releases the optional reference-counted resource and two embedded string allocations.
// 0x0000000140B8C400
void sub_0000000140B8C400(Owner_C06F40* p){if(p->ownsResource){Resource_C06F40* resource=p->resource;if(resource&&_InterlockedExchangeAdd16(&resource->refs,-1)==1){resource->Destroy(0);Allocator_C06F40* allocator=(Allocator_C06F40*)((char*)sub_0000000140750C80()+0x1a8);allocator->Free(resource);}}p->ownsResource=false;_ReadWriteBarrier();if(p->ownsSecond){if(p->secondCapacity>=0){void* data=p->secondData;sub_0000000140B3AC60()->Free(data);}}p->ownsSecond=false;_ReadWriteBarrier();if(p->firstCapacity>=0){void* data=p->firstData;sub_0000000140B3AC60()->Free(data);}}



