// iblis: std:c++17
#include <new>
struct IAllocator_415AEB00{virtual void Slot0();virtual void*Allocate(unsigned long long,unsigned long long);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
void* sub_000000014008F8C0(void*,const void*); // 0x000000014008F8C0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
union Tagged14005F1C0{unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
extern void* g_0000000141717548[]; // 0x0000000141717548
extern void* g_00000001417BF950[]; // 0x00000001417BF950
struct Storage_141119790;inline void Destroy(Storage_141119790&);
struct Storage_141119790{Tagged14005F1C0 tag;char inlineTail[32];Storage_141119790(Storage_141119790&&other){tag.nValue=1;sub_000000014008F8C0(&tag.nValue,&other.tag.nValue);}~Storage_141119790(){Destroy(*this);}};
struct Tail_141119790{Storage_141119790 storage;unsigned long long code;unsigned long long extra;Tail_141119790(Tail_141119790&&other):storage(static_cast<Storage_141119790&&>(other.storage)),code(other.code),extra(other.extra){}};
struct Capture_141119790{void*owner;Tail_141119790 tail;};
struct Callable_141119790{const void*vtable;void*owner;Tail_141119790 tail;Callable_141119790(Capture_141119790&source):vtable(g_0000000141717548),owner(source.owner),tail(static_cast<Tail_141119790&&>(source.tail)){vtable=g_00000001417BF950;}};
inline void Destroy(Storage_141119790&storage){void*p;if(storage.tag.bHeap)p=reinterpret_cast<void*>(storage.tag.nValue&~1ull);else p=&storage;if(p){reinterpret_cast<void(*)(void*,int)>((*reinterpret_cast<void***>(p))[0])(p,0);sub_000000014005F1C0(&storage.tag);}}
// The callable is 72 bytes: vtable, owner, the 40-byte nested callable storage and two trailing words.
// 0x0000000141119790
Tagged14005F1C0* sub_0000000141119790(Tagged14005F1C0*self,Capture_141119790 source){self->nValue=1;auto memory=static_cast<Callable_141119790*>(sub_0000000140BB4BD0()->Allocate(72,16));if(static_cast<void*>(memory)!=self)self->nValue=reinterpret_cast<unsigned long long>(memory)|1;new(memory)Callable_141119790(source);return self;}




