#include <intrin.h>
#include <utility>
struct RefCount_14090FB40{virtual void Slot0();virtual void Slot1();virtual void Destroy();virtual void DeleteThis();long volatile nUses,nWeaks;};
struct SharedPtr_140097000;
SharedPtr_140097000* sub_0000000140097000(SharedPtr_140097000* pThis, SharedPtr_140097000* pOther);   // 0x0000000140097000
struct Shared_14057A710{void*p;RefCount_14090FB40*c;Shared_14057A710(Shared_14057A710&&o):p(o.p),c(o.c){o.p=nullptr;o.c=nullptr;}Shared_14057A710&operator=(Shared_14057A710&&o){sub_0000000140097000(reinterpret_cast<SharedPtr_140097000*>(this), reinterpret_cast<SharedPtr_140097000*>(&o));return *this;}~Shared_14057A710(){if(c&&_InterlockedExchangeAdd(&c->nUses,-1)==1){auto q=c;q->Destroy();long n=_InterlockedExchangeAdd(&q->nWeaks,-1);if(n-1==0)c->DeleteThis();}}};
struct Array_14057A710{char pad[0x38];Shared_14057A710*p;};
// 0x000000014057A710
void sub_000000014057A710(Array_14057A710*a,unsigned long long i,unsigned long long j){std::swap(a->p[i],a->p[j]);}
