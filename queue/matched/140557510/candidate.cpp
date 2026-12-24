// Ported by tools/clone_port.py from the verified 0x0000000140557690 (sub_0000000140557690): the same code once relocations are masked.
#include <new>

#include <intrin.h>
struct Control_140522D90{void*v;volatile long strong;};
struct Object_140522D90{char prefix[0xb8];unsigned char flag;char gap[7];unsigned char storage[0x48];void*ptr;Control_140522D90*control;int a,b;};
struct Weak{void*ptr;Control_140522D90*control;};
struct Owner_140528D00;
struct Copy_140522D90
{
    Copy_140522D90(const Copy_140522D90& src);   // 0x0000000140522D90
};
void sub_0000000140522910(Object_140522D90*,Weak*); // 0x0000000140522910
void sub_0000000140528D00(Owner_140528D00*); // 0x0000000140528D00
// iblis: differs verified full597630 cleanup proves Owner with controls110/128; legacy void carrier is same physical address.
struct Snapshot{Object_140522D90 object;Weak weak;};
// Inferred grouping of the actual120-byte hexadecimal copied object and appended16-byte promoted weak reference; full copied extent grounded by58B680, cleanup owner second-control128.
// 0x0000000140557510
bool sub_0000000140557510(char*self){auto source=reinterpret_cast<Snapshot*>(self+8);Snapshot snapshot;((Object_140522D90*)new (&snapshot.object) Copy_140522D90(*(const Copy_140522D90*)(&source->object)));auto ref=source->weak.control;snapshot.weak.ptr=source->weak.ptr;snapshot.weak.control=ref;if(ref){long count=__iso_volatile_load32((const volatile int*)&ref->strong);while(count){auto old=_InterlockedCompareExchange(&ref->strong,count+1,count);if(old==count)break;count=old;}if(!count)snapshot.weak.ptr=nullptr;}sub_0000000140522910(&snapshot.object,&snapshot.weak);sub_0000000140528D00(reinterpret_cast<Owner_140528D00*>(&snapshot));return true;}


