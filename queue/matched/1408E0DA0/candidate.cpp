#include <intrin.h>
#include <cstring>
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
struct Ref{volatile long count;};struct Shared{Ref*ref;Shared(Ref*r):ref(r){_InterlockedIncrement(&ref->count);}~Shared(){if(_InterlockedExchangeAdd(&ref->count,-1)-1<=0)sub_0000000140B3AC60()->Free(ref);}};struct Point{float x,y,z;};union Payload{Point value;unsigned char representation[16];Payload(const Point&v):value(v){}};
#pragma pack(push,4)
struct Event{Shared shared;int kind;Payload payload;Event(Ref*r,const Payload&p):shared(r),kind(3),payload(p){}};
#pragma pack(pop)
struct Owner{char gap[0x19];bool disabled;};
struct Owner_1408E11A0;
struct Key_1408E11A0;
bool sub_00000001408E11A0(Owner_1408E11A0* pOwner, Key_1408E11A0** ppKey, void* pExtra);   // 0x00000001408E11A0
struct Entry_1408E1210;
struct Array_1408E1210;
Entry_1408E1210* sub_00000001408E1210(Array_1408E1210* pArray, Entry_1408E1210* pEntry);   // 0x00000001408E1210
// Non-original union payload model uses observed16-byte representation copy; inactive union bytes copied as object representation, not scalar indeterminate reads. Event28B physicalpacked layout.
// 0x00000001408E0DA0
bool sub_00000001408E0DA0(Owner*self,Ref**ref,const Point*value){if(!sub_00000001408E11A0((Owner_1408E11A0*)self, (Key_1408E11A0**)ref, (void*)value)){if(!self->disabled){Payload payload(*value);Event event(*ref,payload);sub_00000001408E1210((Array_1408E1210*)(reinterpret_cast<char*>(self)+0x30), (Entry_1408E1210*)&event);}return false;}return true;}
