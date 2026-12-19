struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
#include <intrin.h>
struct Pools;
Pools* sub_00000001407C14D0(); // 0x00000001407C14D0
struct Job_1407CBE20{virtual void Destroy(int);char unknown[0x20];volatile short references;};
struct Array_1407CBE20{Job_1407CBE20** data;long long size,capacity;};
struct PoolAllocator_1407CBE20:IAllocator_415AEB00{};
// Inferred counted-job array destruction, with native atomic16 release.
// 0x00000001407CBE20
void sub_00000001407CBE20(Array_1407CBE20* self){auto p=self->data;auto end=p+self->size;for(;p!=end;++p){auto job=*p;if(job&&_InterlockedExchangeAdd16(&job->references,-1)==1){job->Destroy(0);auto global=sub_00000001407C14D0();((PoolAllocator_1407CBE20*)((char*)global+0x1A8))->Free(job);}}if(self->capacity>=0){auto memory=self->data;sub_0000000140BB4BD0()->Free(memory);self->data=nullptr;}}
