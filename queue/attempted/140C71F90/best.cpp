#include <intrin.h>
struct Control{virtual void Slot0();virtual void Slot1();virtual void Destroy();virtual void DeleteThis();volatile long uses,weaks;};
struct Owner{void*gap;void*object;Control*rep;void*callback;unsigned char flag;};
void sub_0000000140C719F0(void*,int,unsigned char,void*); // 0x0000000140C719F0
inline void* GetWeak(Owner*self){auto rep=self->rep;if(!rep)return nullptr;for(;;){long count=rep->uses;if(!count)return nullptr;if(_InterlockedCompareExchange(&rep->uses,count+1,count)==count)break;}auto object=self->object;if(_InterlockedExchangeAdd(&rep->uses,-1)==1){rep->Destroy();long weak=_InterlockedExchangeAdd(&rep->weaks,-1);if(weak-1==0)rep->DeleteThis();}return object;}
// Non-original weak-lock temporary get/release boundary; callback executes aftertemporarystrongowner release, asobserved.
// 0x0000000140C71F90
void sub_0000000140C71F90(Owner*self,const int*value,void*argument){int code=*value;auto object=GetWeak(self);if(object)sub_0000000140C719F0(self->callback,code,self->flag,argument);}
