#include <intrin.h>
#include <cstring>
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Ref{volatile long count;};struct Shared{Ref*ref;Shared(Ref*r):ref(r){_InterlockedIncrement(&ref->count);}~Shared(){if(_InterlockedExchangeAdd(&ref->count,-1)-1<=0)sub_0000000140BB4BD0()->Free(ref);}};union Payload_1409531A0{bool value;unsigned char representation[16];Payload_1409531A0(bool v):value(v){}};
#pragma pack(push,4)
struct Event{Shared shared;int kind;Payload_1409531A0 payload;Event(Ref*r,const Payload_1409531A0&p):shared(r),kind(0),payload(p){}};
#pragma pack(pop)
struct Owner{char gap[0x31];bool disabled;};
struct Owner_140953B10;
struct Key_140953B10;
bool sub_0000000140953B10(Owner_140953B10* pOwner, Key_140953B10** ppKey, void* pExtra);   // 0x0000000140953B10
struct Entry_140953F20;struct Array_140953F20;
Entry_140953F20* sub_0000000140953F20(Array_140953F20*,Entry_140953F20*); // 0x0000000140953F20
// Non-original union payload model uses observed16-byte representation copy; inactive union bytes copied as object representation, not scalar indeterminate reads. Event28B physicalpacked layout.
// 0x00000001409531A0
bool sub_00000001409531A0(Owner*self,Ref**ref,bool value){bool probe=value;if(!sub_0000000140953B10((Owner_140953B10*)self, (Key_140953B10**)ref, (void*)&probe)){if(!self->disabled){Payload_1409531A0 payload(value);Event event(*ref,payload);sub_0000000140953F20(reinterpret_cast<Array_140953F20*>(reinterpret_cast<char*>(self)+0x48),reinterpret_cast<Entry_140953F20*>(&event));}return false;}return true;}

