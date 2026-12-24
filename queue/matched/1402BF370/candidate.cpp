#include <intrin.h>
struct Control{virtual void S0();virtual void S1();virtual void Destroy();virtual void Delete();volatile long strong,weak;};
struct Shared{void* object;Control* control;~Shared(){Control* c=control;if(c&&_InterlockedExchangeAdd(&c->strong,-1)==1){c->Destroy();if(_InterlockedExchangeAdd(&c->weak,-1)==1)c->Delete();}}};
struct IAllocator_415AEB00{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x140B3AC60
struct Array{Shared* data;unsigned long long count;long long capacity;};
// 0x1402BF370
void sub_00000001402BF370(void*,void*,Array* a){for(Shared* p=a->data,*end=p+a->count;p!=end;++p)p->~Shared();if(a->capacity>=0){Shared* data=a->data;sub_0000000140B3AC60()->Free(data);a->data=nullptr;}}
