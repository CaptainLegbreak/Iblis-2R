#include <intrin.h>
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
struct Global_140750C80;
Global_140750C80* sub_0000000140750C80(); // 0x0000000140750C80
struct Job_1405AD340{virtual void Destroy(int);char unknown[0x20];volatile short references;volatile unsigned char status;};
struct Handle_1405AD340{Job_1405AD340* job;};
struct Owner_1405AD340{char unknown[0x1A0];void* queue;};
bool sub_0000000140750DD0(Owner_1405AD340*,void*,int,signed char); // 0x0000000140750DD0
struct Allocator_1405AD340{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void Free(void*);};
// non-original: inferred polling/atomic16 completion-handle model; conservative full worker declaration.
// 0x00000001405AD340
int sub_00000001405AD340(Owner_1405AD340* self,Handle_1405AD340* handle){
 while(handle->job->status==0){if(!sub_0000000140750DD0(self,self->queue,2,-1))Sleep(0);}
 bool complete=handle->job->status==1;auto job=handle->job;
 if(job&&_InterlockedExchangeAdd16(&job->references,-1)==1){job->Destroy(0);auto global=sub_0000000140750C80();((Allocator_1405AD340*)((char*)global+0x1A8))->Free(job);}
 return complete;
}
