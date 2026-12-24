
## 2r-lanes0406-esk (esk), 2026-12-16 22:00:49

Original-image compatibility: authenticated original88ea guarded runner; recovered and missing pages excluded. Full brief reviewed.

Ten owning-element probes. Manual custom owner412 B; true Release-before-store body413 B once forceinlined. Real std::unique_ptr with custom global-heap deleter identical413 B; separate alias/nonalias placement construction gives408 B/126 scratch-register/scheduling differences. Actual virtual allocator interface identical to explicit view. POD scalar ownership ABI+manual/automatic scope disposal410 B; these are diagnostic only. Real std::uninitialized_copy(move_iterators)407 B and C++17 uninitialized_move404 B. Native has inputR15,ownerRSI,maskR12,zeroRBX,dataR14; our register allocation and first capacity-load scheduling differ. Final source returns to explicit real-header unique_ptr view, labelled as inferred original-template identity. The canonical child-range destructor and both heap interfaces are retained. Move side effect zeroes each source before destination initialization; alias arm uses its own move construction, keeping local disposal semantics.
```cpp
// non-original: std::unique_ptr/custom-deleter element view models the observed owning move, pointer-size layout, and final disposal; original template identity is unproved.
#include <memory>
#include <new>
#include <utility>
struct IAllocator_415AEB00 {virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60
class Heap {public:virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void free(void*);};
extern char g_0000000141998D18[]; // 0x0000000141998D18
struct Object_1405F8A90 {virtual void Destroy(unsigned);};
void sub_00000001405F8A90(Object_1405F8A90**,Object_1405F8A90**); // 0x00000001405F8A90
struct Delete_1405F7710 {void operator()(Object_1405F8A90* object)const {object->Destroy(0);((Heap*)g_0000000141998D18)->free(object);}};
using Owned_1405F7710=std::unique_ptr<Object_1405F8A90,Delete_1405F7710>;
static_assert(sizeof(Owned_1405F7710)==8,"owning-element layout");
struct Children_00000001405F7690 {Object_1405F8A90** ppData;unsigned long long nCount,nCapacity:63,bNotOwned:1;};
struct Object_00000001405F7690 {char unknown[0x58];Children_00000001405F7690 tChildren;};
__forceinline void Grow_1405F7710(Children_00000001405F7690* p,unsigned long long extra){auto capacity=p->nCapacity,required=capacity+extra;if(required>capacity){auto half=p->nCapacity>>1;unsigned long long grow=extra;if(half+capacity>=required)grow=half;grow+=capacity;p->nCapacity=grow;auto a=sub_0000000140B3AC60();auto fresh=(Owned_1405F7710*)a->Allocate(grow*8,16);auto out=fresh;auto old=(Owned_1405F7710*)p->ppData;for(auto q=old,end=q+p->nCount;q!=end;++q,++out)new(out)Owned_1405F7710(std::move(*q));sub_00000001405F8A90(p->ppData,p->ppData+p->nCount);if(!p->bNotOwned){auto memory=p->ppData;auto a=sub_0000000140B3AC60();a->Free(memory);}p->bNotOwned=0;p->ppData=(Object_1405F8A90**)fresh;}}
__forceinline void Append_1405F7710(Children_00000001405F7690* p,Owned_1405F7710&& value){auto old=(Owned_1405F7710*)p->ppData;unsigned long long index=&value-old;if(p->nCount==p->nCapacity){Grow_1405F7710(p,1);old=(Owned_1405F7710*)p->ppData;}if(index<p->nCount)new(old+p->nCount)Owned_1405F7710(std::move(old[index]));else new(old+p->nCount)Owned_1405F7710(std::move(value));++p->nCount;}
// Appends an owning child pointer and consumes its local ownership wrapper.
// 0x00000001405F7710
void sub_00000001405F7710(Object_00000001405F7690* p,Object_1405F8A90* child){if(child){Owned_1405F7710 value(child);Append_1405F7710(&p->tChildren,std::move(value));}}

```
