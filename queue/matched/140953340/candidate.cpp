#include <intrin.h>
#include <cstring>
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Ref{volatile long count;};struct Shared{Ref*ref;Shared(Ref*r):ref(r){_InterlockedIncrement(&ref->count);}~Shared(){if(_InterlockedExchangeAdd(&ref->count,-1)-1<=0)sub_0000000140BB4BD0()->Free(ref);}};struct Point{float x,y,z;};union Payload{Point value;unsigned char representation[16];Payload(const Point&v):value(v){}};
#pragma pack(push,4)
struct Event{Shared shared;int kind;Payload payload;Event(Ref*r,const Payload&p):shared(r),kind(3),payload(p){}};
#pragma pack(pop)
struct Owner{char gap[0x31];bool disabled;};
bool sub_0000000140953CB0(Owner*,Ref**,const Point*); // 0x0000000140953CB0
void sub_0000000140953F20(void*,Event*); // 0x0000000140953F20
// Non-original union payload model uses observed16-byte representation copy; inactive union bytes copied as object representation, not scalar indeterminate reads. Event28B physicalpacked layout.
// 0x0000000140953340
bool sub_0000000140953340(Owner*self,Ref**ref,const Point*value){if(!sub_0000000140953CB0(self,ref,value)){if(!self->disabled){Payload payload(*value);Event event(*ref,payload);sub_0000000140953F20(reinterpret_cast<char*>(self)+0x48,&event);}return false;}return true;}

