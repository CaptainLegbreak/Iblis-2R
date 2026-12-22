#include <intrin.h>
struct Object_140CC84C0{void** vtable;char unknown[0x49];bool active;char tail[0x13E];void* owner;};
void sub_000000014066E600(Object_140CC84C0*); // 0x000000014066E600
void sub_00000001406B1890(void*,int,void*,void*); // 0x00000001406B1890
struct Item_140CC8750{void* unknown;void* id;int index;};
struct Rep_140CC8750{virtual void a();virtual void b();virtual void Destroy();virtual void Delete();volatile long uses,weaks;void Release(){if(_InterlockedExchangeAdd(&uses,-1)==1){Destroy();auto local1 = _InterlockedExchangeAdd(&weaks,-1);
if(local1-1==0)Delete();}}};
struct Ref_140CC8750{Item_140CC8750* object;Rep_140CC8750* rep;~Ref_140CC8750(){if(rep)rep->Release();}};
// Inferred widget item action taking an owning reference by value, released on all exits.
// 0x0000000140CC8750
void sub_0000000140CC8750(Object_140CC84C0* self,Ref_140CC8750 value){if(self&&value.object){auto item=value.object;auto id=((void*(*)(Object_140CC84C0*))self->vtable[11])(self);if(id==item->id){if(item->index>-1)sub_00000001406B1890(self->owner,item->index,nullptr,reinterpret_cast<void*>(2));else if(self->active)sub_000000014066E600(self);}}}
