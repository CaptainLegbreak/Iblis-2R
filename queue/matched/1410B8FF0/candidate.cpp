// iblis: std:c++17
#include <new>
struct IAllocator_415AEB00{virtual void Slot0();virtual void*Allocate(unsigned long long,unsigned long long);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
void* Payload_1410B91F0(void*,const void*); // 0x00000001400660D0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
union Tagged14005F1C0{unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005EF70(Tagged14005F1C0*); // 0x000000014005EF70
extern void* g_000000014162B7F8[]; // 0x000000014162B7F8
extern void* g_00000001416D8208[]; // 0x00000001416D8208
struct Storage;inline void Destroy(Storage&);
struct Storage{Tagged14005F1C0 tag;char inlineTail[32];char unknownTail[8];Storage(Storage&&other){Payload_1410B91F0(&tag.nValue,&other.tag.nValue);}~Storage(){Destroy(*this);}};
struct Tail{Storage storage;unsigned long long code;Tail(Tail&&other):storage(static_cast<Storage&&>(other.storage)),code(other.code){}};
struct Capture{void*owner;Tail tail;};
struct Callable{const void*vtable;void*owner;Tail tail;Callable(Capture&source):vtable(g_000000014162B7F8),owner(source.owner),tail(static_cast<Tail&&>(source.tail)){vtable=g_00000001416D8208;}};
inline void Destroy(Storage&storage){void*p;if(storage.tag.bHeap)p=reinterpret_cast<void*>(storage.tag.nValue&~1ull);else p=&storage;if(p){reinterpret_cast<void(*)(void*,int)>((*reinterpret_cast<void***>(p))[0])(p,0);sub_000000014005EF70(&storage.tag);}}
// Inferred allocated72B callable; source code offset38/output40 prove48B storage region, helper threshold proves40B inline cap, remaining8 B are explicitly unknown and untouched.
// 0x00000001410B8FF0
Tagged14005F1C0* sub_00000001410B8FF0(Tagged14005F1C0*self,Capture source){self->nValue=1;auto memory=static_cast<Callable*>(sub_0000000140B3AC60()->Allocate(72,16));if(static_cast<void*>(memory)!=self)self->nValue=reinterpret_cast<unsigned long long>(memory)|1;new(memory)Callable(source);return self;}




