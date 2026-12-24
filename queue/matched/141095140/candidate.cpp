// iblis: std:c++17
#include <new>
struct IAllocator_415AEB00{virtual void Slot0();virtual void*Allocate(unsigned long long,unsigned long long);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
void* sub_000000014007FF80(void*,const void*); // 0x000000014007FF80
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
union Tagged14005F1C0{unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005EF70(Tagged14005F1C0*); // 0x000000014005EF70
extern void* g_000000014162B7F8[]; // 0x000000014162B7F8
extern void* g_00000001416D2120[]; // 0x00000001416D2120
struct Storage_141095140;inline void Destroy(Storage_141095140&);
struct Storage_141095140{Tagged14005F1C0 tag;char inlineTail[32];Storage_141095140(Storage_141095140&&other){tag.nValue=1;sub_000000014007FF80(&tag.nValue,&other.tag.nValue);}~Storage_141095140(){Destroy(*this);}};
struct Tail_141095140{Storage_141095140 storage;unsigned long long code;unsigned long long extra;Tail_141095140(Tail_141095140&&other):storage(static_cast<Storage_141095140&&>(other.storage)),code(other.code),extra(other.extra){}};
struct Capture_141095140{void*owner;Tail_141095140 tail;};
struct Callable_141095140{const void*vtable;void*owner;Tail_141095140 tail;Callable_141095140(Capture_141095140&source):vtable(g_000000014162B7F8),owner(source.owner),tail(static_cast<Tail_141095140&&>(source.tail)){vtable=g_00000001416D2120;}};
inline void Destroy(Storage_141095140&storage){void*p;if(storage.tag.bHeap)p=reinterpret_cast<void*>(storage.tag.nValue&~1ull);else p=&storage;if(p){reinterpret_cast<void(*)(void*,int)>((*reinterpret_cast<void***>(p))[0])(p,0);sub_000000014005EF70(&storage.tag);}}
// The callable is 72 bytes: vtable, owner, the 40-byte nested callable storage and two trailing words.
// 0x0000000141095140
Tagged14005F1C0* sub_0000000141095140(Tagged14005F1C0*self,Capture_141095140 source){self->nValue=1;auto memory=static_cast<Callable_141095140*>(sub_0000000140B3AC60()->Allocate(72,16));if(static_cast<void*>(memory)!=self)self->nValue=reinterpret_cast<unsigned long long>(memory)|1;new(memory)Callable_141095140(source);return self;}




