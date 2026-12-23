// Ported by tools/clone_port.py from the verified 0x00000001405C6240 (sub_00000001405C6240): the same code once relocations are masked.
#include <new>

#include <intrin.h>
struct Control_140591720{void*v;volatile long strong;};
struct Object_140591720{char prefix[0xb8];unsigned char flag;char gap[7];unsigned char storage[0x48];void*ptr;Control_140591720*control;int a,b;};
struct Weak{void*ptr;Control_140591720*control;};
struct Owner_1408470F0;
struct Copy_140591720
{
    Copy_140591720(const Copy_140591720& src);   // 0x0000000140591720
};
void sub_0000000140846B80(Object_140591720*,Weak*); // 0x0000000140846B80
void sub_00000001408470F0(Owner_1408470F0*); // 0x00000001408470F0
// iblis: differs verified full597630 cleanup proves Owner with controls110/128; legacy void carrier is same physical address.
struct Snapshot{Object_140591720 object;Weak weak;};
// Inferred grouping of the actual120-byte hexadecimal copied object and appended16-byte promoted weak reference; full copied extent grounded by58B680, cleanup owner second-control128.
// 0x0000000140847D30
bool sub_0000000140847D30(char*self){auto source=reinterpret_cast<Snapshot*>(self+8);Snapshot snapshot;((Object_140591720*)new (&snapshot.object) Copy_140591720(*(const Copy_140591720*)(&source->object)));auto ref=source->weak.control;snapshot.weak.ptr=source->weak.ptr;snapshot.weak.control=ref;if(ref){long count=__iso_volatile_load32((const volatile int*)&ref->strong);while(count){auto old=_InterlockedCompareExchange(&ref->strong,count+1,count);if(old==count)break;count=old;}if(!count)snapshot.weak.ptr=nullptr;}sub_0000000140846B80(&snapshot.object,&snapshot.weak);sub_00000001408470F0(reinterpret_cast<Owner_1408470F0*>(&snapshot));return true;}


