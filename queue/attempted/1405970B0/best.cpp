#include <algorithm>
#include <intrin.h>
struct Control{virtual void Slot0();virtual void Slot1();virtual void Destroy();virtual void DeleteThis();volatile long uses,weaks;};
struct Shared{void*object;Control*rep;Shared& operator=(Shared&& other){auto object=other.object;auto count=other.rep;other.object=nullptr;other.rep=nullptr;this->object=object;auto old=rep;rep=count;if(old&&_InterlockedExchangeAdd(&old->uses,-1)==1){old->Destroy();if(_InterlockedExchangeAdd(&old->weaks,-1)==1)old->DeleteThis();}return *this;}};
// Non-original names for actual16B shared owner move-assignment range.
// 0x00000001405970B0
Shared* sub_00000001405970B0(Shared*first,Shared*last,Shared*out){for(;first!=last;++out,++first){auto object=first->object;auto count=first->rep;first->object=nullptr;first->rep=nullptr;out->object=object;auto old=out->rep;out->rep=count;if(old&&_InterlockedExchangeAdd(&old->uses,-1)==1){old->Destroy();if(_InterlockedExchangeAdd(&old->weaks,-1)==1)old->DeleteThis();}}return out;}


