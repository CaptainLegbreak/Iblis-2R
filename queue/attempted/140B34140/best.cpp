#include <intrin.h>
struct WorkObject{virtual void Slot0();virtual void Destroy();virtual void Slot2();virtual int GetStatus();long refs;char gap[0x30-12];unsigned char flag;};
struct Pair{WorkObject*object;volatile long long*counter;};struct Work{void*head;char info;};
__declspec(noalias) void sub_0000000140B2DE00(void*,Pair*,void*); // 0x0000000140B2DE00
extern "C" __declspec(dllimport) int __stdcall SetEvent(void*);
struct Owner{void*event;unsigned char flag;char gap[3];int status;void(*callback)(void*,Work*,void*);void*context;void Complete(Work&,void*);};
// Non-original observer/pair names; preserves actual externalcounter increment+1 andobject refdecrement separately.
// 0x0000000140B34140
void Owner::Complete(Work&argument,void*value){auto self=this;auto work=&argument;{Pair pair;sub_0000000140B2DE00(reinterpret_cast<char*>(work)+8,&pair,value);auto object=pair.object;self->flag=object->flag;self->status=object->GetStatus();if(pair.counter){_InterlockedExchangeAdd64(pair.counter,1);object=pair.object;}if(_InterlockedExchangeAdd(&object->refs,-1)==1)pair.object->Destroy();}if(self->callback)self->callback(self->context,work,value);SetEvent(self->event);}


