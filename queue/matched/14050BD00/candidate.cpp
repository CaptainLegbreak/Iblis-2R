#include <intrin.h>
#include <utility>
struct RefCount_14089E520{virtual void Slot0();virtual void Slot1();virtual void Destroy();virtual void DeleteThis();long volatile nUses,nWeaks;};
struct SharedPtr_1400869B0;
SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0
struct Shared_14050BD00{void*p;RefCount_14089E520*c;Shared_14050BD00(Shared_14050BD00&&o):p(o.p),c(o.c){o.p=nullptr;o.c=nullptr;}Shared_14050BD00&operator=(Shared_14050BD00&&o){sub_00000001400869B0(reinterpret_cast<SharedPtr_1400869B0*>(this), reinterpret_cast<SharedPtr_1400869B0*>(&o));return *this;}~Shared_14050BD00(){if(c&&_InterlockedExchangeAdd(&c->nUses,-1)==1){auto q=c;q->Destroy();long n=_InterlockedExchangeAdd(&q->nWeaks,-1);if(n-1==0)c->DeleteThis();}}};
struct Array_14050BD00{char pad[0x38];Shared_14050BD00*p;};
// 0x000000014050BD00
void sub_000000014050BD00(Array_14050BD00*a,unsigned long long i,unsigned long long j){std::swap(a->p[i],a->p[j]);}
