#include <intrin.h>
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
struct Global_1407C14D0;
Global_1407C14D0* sub_00000001407C14D0(); // 0x00000001407C14D0
struct Job_14061CB20{virtual void Destroy(int);char unknown[0x20];volatile short references;volatile unsigned char status;};
struct Handle_14061CB20{Job_14061CB20* job;};
struct Owner_14061CB20{char unknown[0x1A0];void* queue;};
bool sub_00000001407C1620(Owner_14061CB20*,void*,int,signed char); // 0x00000001407C1620
struct Allocator_14061CB20{virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void Free(void*);};
// non-original: inferred polling/atomic16 completion-handle model; conservative full worker declaration.
// 0x000000014061CB20
int sub_000000014061CB20(Owner_14061CB20* self,Handle_14061CB20* handle){
 while(handle->job->status==0){if(!sub_00000001407C1620(self,self->queue,2,-1))Sleep(0);}
 bool complete=handle->job->status==1;auto job=handle->job;
 if(job&&_InterlockedExchangeAdd16(&job->references,-1)==1){job->Destroy(0);auto global=sub_00000001407C14D0();((Allocator_14061CB20*)((char*)global+0x1A8))->Free(job);}
 return complete;
}
