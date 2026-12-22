#include <algorithm>
#include <intrin.h>
struct Control{virtual void Slot0();virtual void Slot1();virtual void Destroy();virtual void DeleteThis();volatile long uses,weaks;};
struct Shared{void*object;Control*rep;Shared& operator=(Shared&& other){auto object=other.object;auto count=other.rep;other.object=nullptr;other.rep=nullptr;this->object=object;auto old=rep;rep=count;if(old&&_InterlockedExchangeAdd(&old->uses,-1)==1){old->Destroy();if(_InterlockedExchangeAdd(&old->weaks,-1)==1)old->DeleteThis();}return *this;}};
// Non-original names for actual16B shared owner move-assignment range.
// 0x00000001405970B0
Shared* sub_00000001405970B0(Shared*first,Shared*last,Shared*out){ Shared*& l_out = out; struct { Shared* v; } firstHeld;   // non-original: a one-member struct decides the register
    firstHeld.v = first;for(;firstHeld.v!=last;++l_out,++firstHeld.v){auto object=firstHeld.v->object;auto count=firstHeld.v->rep;firstHeld.v->object=nullptr;firstHeld.v->rep=nullptr;l_out->object=object;auto old=l_out->rep;l_out->rep=count;if(old&&_InterlockedExchangeAdd(&old->uses,-1)==1){old->Destroy();if(_InterlockedExchangeAdd(&old->weaks,-1)==1)old->DeleteThis();}}return l_out;}


