#include <intrin.h>
struct Control_14058B680{void*v;volatile long strong;};
struct Object_14058B680{char prefix[0xb8];unsigned char flag;char gap[7];unsigned char storage[0x48];void*ptr;Control_14058B680*control;int a,b;};
struct Weak{void*ptr;Control_14058B680*control;};
struct Owner_140597630;
Object_14058B680* sub_000000014058B680(Object_14058B680*,const Object_14058B680*); // 0x000000014058B680
void sub_000000014058B200(Object_14058B680*,Weak*); // 0x000000014058B200
void sub_0000000140597630(Owner_140597630*); // 0x0000000140597630
// iblis: differs verified full597630 cleanup proves Owner with controls110/128; legacy void carrier is same physical address.
struct Snapshot{Object_14058B680 object;Weak weak;};
// Inferred grouping of the actual120-byte hexadecimal copied object and appended16-byte promoted weak reference; full copied extent grounded by58B680, cleanup owner second-control128.
// 0x00000001405C6240
bool sub_00000001405C6240(char*self){auto source=reinterpret_cast<Snapshot*>(self+8);Snapshot snapshot;sub_000000014058B680(&snapshot.object,&source->object);auto ref=source->weak.control;snapshot.weak.ptr=source->weak.ptr;snapshot.weak.control=ref;if(ref){long count=__iso_volatile_load32((const volatile int*)&ref->strong);while(count){auto old=_InterlockedCompareExchange(&ref->strong,count+1,count);if(old==count)break;count=old;}if(!count)snapshot.weak.ptr=nullptr;}sub_000000014058B200(&snapshot.object,&snapshot.weak);sub_0000000140597630(reinterpret_cast<Owner_140597630*>(&snapshot));return true;}


