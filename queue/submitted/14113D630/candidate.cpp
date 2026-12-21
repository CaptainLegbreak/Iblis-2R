// iblis: std:c++17
#include <new>
struct IAllocator_415AEB00{virtual void Slot0();virtual void*Allocate(unsigned long long,unsigned long long);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
void* Payload_14113D830(void*,const void*); // 0x000000014006B8F0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
union Tagged14005F1C0{unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x000000014005F1C0
extern void* g_0000000141717548[]; // 0x0000000141717548
extern void* g_00000001417C5810[]; // 0x00000001417C5810
struct Storage;inline void Destroy(Storage&);
struct Storage{Tagged14005F1C0 tag;char inlineTail[32];char unknownTail[8];Storage(Storage&&other){Payload_14113D830(&tag.nValue,&other.tag.nValue);}~Storage(){Destroy(*this);}};
struct Tail{Storage storage;unsigned long long code;Tail(Tail&&other):storage(static_cast<Storage&&>(other.storage)),code(other.code){}};
struct Capture{void*owner;Tail tail;};
struct Callable{const void*vtable;void*owner;Tail tail;Callable(Capture&source):vtable(g_0000000141717548),owner(source.owner),tail(static_cast<Tail&&>(source.tail)){vtable=g_00000001417C5810;}};
inline void Destroy(Storage&storage){void*p;if(storage.tag.bHeap)p=reinterpret_cast<void*>(storage.tag.nValue&~1ull);else p=&storage;if(p){reinterpret_cast<void(*)(void*,int)>((*reinterpret_cast<void***>(p))[0])(p,0);sub_000000014005F1C0(&storage.tag);}}
// Inferred allocated72B callable; source code offset38/output40 prove48B storage region, helper threshold proves40B inline cap, remaining8 B are explicitly unknown and untouched.
// 0x000000014113D630
Tagged14005F1C0* sub_000000014113D630(Tagged14005F1C0*self,Capture source){self->nValue=1;auto memory=static_cast<Callable*>(sub_0000000140BB4BD0()->Allocate(72,16));if(static_cast<void*>(memory)!=self)self->nValue=reinterpret_cast<unsigned long long>(memory)|1;new(memory)Callable(source);return self;}




