#include <intrin.h>
struct Object_140C4D2B0{void** vtable;char unknown[0x49];bool active;char tail[0x13E];void* owner;};
struct Item_140C4D540{void* unknown;void* id;int index;};
struct Rep_140C4D540{virtual void a();virtual void b();virtual void Destroy();virtual void Delete();volatile long uses,weaks;void Release(){if(_InterlockedExchangeAdd(&uses,-1)==1){Destroy();auto local1 = _InterlockedExchangeAdd(&weaks,-1);
if(local1-1==0)Delete();}}};
struct Ref_140C4D540{Item_140C4D540* object;Rep_140C4D540* rep;~Ref_140C4D540(){if(rep)rep->Release();}};
void sub_0000000140CAB560(Object_140C4D2B0* self,int index); // 0x0000000140CAB560

// A widget item action that takes an owning reference by value: tells the widget which of its items it was.
// 0x0000000140CAB1F0
void sub_0000000140CAB1F0(Object_140C4D2B0* self,Ref_140C4D540 value)
{
    if (self && value.object)
    {
        auto item = value.object;
        auto id = ((void*(*)(Object_140C4D2B0*))self->vtable[11])(self);
        if (id == item->id)
            sub_0000000140CAB560(self, item->index);
    }
}
