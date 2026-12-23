#include <intrin.h>
#include <cstring>
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Ref{volatile long count;};struct Shared{Ref*ref;Shared(Ref*r):ref(r){_InterlockedIncrement(&ref->count);}~Shared(){if(_InterlockedExchangeAdd(&ref->count,-1)-1<=0)sub_0000000140BB4BD0()->Free(ref);}};struct Point{float x,y,z;};union Payload{Point value;unsigned char representation[16];Payload(const Point&v):value(v){}};
#pragma pack(push,4)
struct Event{Shared shared;int kind;Payload payload;Event(Ref*r,const Payload&p):shared(r),kind(3),payload(p){}};
#pragma pack(pop)
struct Owner{char gap[0x31];bool disabled;};
struct Owner_140953CB0;
struct Key_140953CB0;
bool sub_0000000140953CB0(Owner_140953CB0* pOwner, Key_140953CB0** ppKey, void* pExtra);   // 0x0000000140953CB0
struct Entry_140953F20;
struct Array_140953F20;
Entry_140953F20* sub_0000000140953F20(Array_140953F20* pArray, Entry_140953F20* pEntry);   // 0x0000000140953F20
// Non-original union payload model uses observed16-byte representation copy; inactive union bytes copied as object representation, not scalar indeterminate reads. Event28B physicalpacked layout.
// 0x0000000140953340
bool sub_0000000140953340(Owner*self,Ref**ref,const Point*value){if(!sub_0000000140953CB0((Owner_140953CB0*)self, (Key_140953CB0**)ref, (void*)value)){if(!self->disabled){Payload payload(*value);Event event(*ref,payload);sub_0000000140953F20((Array_140953F20*)(reinterpret_cast<char*>(self)+0x48), (Entry_140953F20*)&event);}return false;}return true;}

