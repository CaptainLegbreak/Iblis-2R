struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
#include <intrin.h>
struct Pools;
Pools* sub_0000000140750C80(); // 0x0000000140750C80
struct Job_14075B130{virtual void Destroy(int);char unknown[0x20];volatile short references;};
struct Array_14075B130{Job_14075B130** data;long long size,capacity;};
struct PoolAllocator_14075B130:IAllocator_415AEB00{};
// Inferred counted-job array destruction, with native atomic16 release.
// 0x000000014075B130
void sub_000000014075B130(Array_14075B130* self){auto p=self->data;auto end=p+self->size;for(;p!=end;++p){auto job=*p;if(job&&_InterlockedExchangeAdd16(&job->references,-1)==1){job->Destroy(0);auto global=sub_0000000140750C80();((PoolAllocator_14075B130*)((char*)global+0x1A8))->Free(job);}}if(self->capacity>=0){auto memory=self->data;sub_0000000140B3AC60()->Free(memory);self->data=nullptr;}}
