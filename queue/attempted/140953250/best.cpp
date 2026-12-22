#include <intrin.h>
#include <cstring>
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Ref{volatile long count;};struct Shared{Ref*ref;Shared(Ref*r):ref(r){_InterlockedIncrement(&ref->count);}~Shared(){if(_InterlockedExchangeAdd(&ref->count,-1)-1<=0)sub_0000000140BB4BD0()->Free(ref);}};
// Non-original union payload model (after the verified 0x1409531A0 unit): the 16-byte representation is copied as four floats.
struct Quad_140953250{float a,b,c,d;};union Payload_140953250{float value;Quad_140953250 representation;Payload_140953250(float v):value(v){}Payload_140953250(const Payload_140953250&o){representation.a=o.representation.a;representation.b=o.representation.b;representation.c=o.representation.c;representation.d=o.representation.d;}};
#pragma pack(push,4)
struct Event_140953250{Shared shared;int kind;Payload_140953250 payload;Event_140953250(Ref*r,const Payload_140953250&p):shared(r),kind(1),payload(p){}};
#pragma pack(pop)
struct Owner{char gap[0x31];bool disabled;};
bool sub_0000000140953BE0(Owner*,Ref**,float*); // 0x0000000140953BE0
struct Entry_140953F20;struct Array_140953F20;
Entry_140953F20* sub_0000000140953F20(Array_140953F20*,Entry_140953F20*); // 0x0000000140953F20
// Sets a float value: when the owner's store did not take it and recording is on, records a change event (kind 1).
// 0x0000000140953250
bool sub_0000000140953250(Owner*self,Ref**ref,float value){float probe=value;if(!sub_0000000140953BE0(self,ref,&probe)){if(!self->disabled){Payload_140953250 payload(value);Event_140953250 event(*ref,payload);sub_0000000140953F20(reinterpret_cast<Array_140953F20*>(reinterpret_cast<char*>(self)+0x48),reinterpret_cast<Entry_140953F20*>(&event));}return false;}return true;}
