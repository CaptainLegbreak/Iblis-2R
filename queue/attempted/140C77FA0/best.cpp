#include <intrin.h>
struct Ref{virtual void S0();virtual void S1();virtual void Destroy();virtual void DeleteThis();long volatile uses,weaks;};
struct Hold{void*object;Ref*ref;void* Get()const{return object;}~Hold(){if(ref&&_InterlockedExchangeAdd(&ref->uses,-1)==1){ref->Destroy();if(_InterlockedExchangeAdd(&ref->weaks,-1)-1==0)ref->DeleteThis();}}};
struct Owner{void*prefix;void*object;Ref*ref;void*context;};
void sub_0000000140C77820(void*,unsigned long long,unsigned long long,void*); // 0x0000000140C77820
inline Hold Lock(Owner*self){auto ref=self->ref;if(ref){long count;do{count=__iso_volatile_load32((const volatile int*)&ref->uses);if(!count)return{nullptr,nullptr};}while(_InterlockedCompareExchange(&ref->uses,count+1,count)!=count);return{self->object,ref};}return{nullptr,nullptr};}
// non-original: ordinary promotion helper returns observed object after temporary strong ownership has ended.
__forceinline void* PromotedObject(Owner*self){auto hold=Lock(self);return hold.object;}
// Inferred strong temporary lifetime ends after boolean test before dispatch; exact control virtual slots10/18 retained.
// 0x0000000140C77FA0
void sub_0000000140C77FA0(Owner*self,const unsigned long long*a,const unsigned long long*b,void*extra){auto bv=*b;auto av=*a;if(PromotedObject(self))sub_0000000140C77820(self->context,av,bv,extra);}


