#include <intrin.h>
struct Object_140C4D2B0{void** vtable;char unknown[0x49];bool active;char tail[0x13E];void* owner;};
void sub_00000001405FECC0(Object_140C4D2B0*); // 0x00000001405FECC0
void sub_00000001406420D0(void*,int,void*,void*); // 0x00000001406420D0
struct Item_140C4D540{void* unknown;void* id;int index;};
struct Rep_140C4D540{virtual void a();virtual void b();virtual void Destroy();virtual void Delete();volatile long uses,weaks;void Release(){if(_InterlockedExchangeAdd(&uses,-1)==1){Destroy();auto local1 = _InterlockedExchangeAdd(&weaks,-1);
if(local1-1==0)Delete();}}};
struct Ref_140C4D540{Item_140C4D540* object;Rep_140C4D540* rep;~Ref_140C4D540(){if(rep)rep->Release();}};
// Inferred widget item action taking an owning reference by value, released on all exits.
// 0x0000000140C4D540
void sub_0000000140C4D540(Object_140C4D2B0* self,Ref_140C4D540 value){if(self&&value.object){auto item=value.object;auto id=((void*(*)(Object_140C4D2B0*))self->vtable[11])(self);if(id==item->id){if(item->index>-1)sub_00000001406420D0(self->owner,item->index,nullptr,reinterpret_cast<void*>(2));else if(self->active)sub_00000001405FECC0(self);}}}
