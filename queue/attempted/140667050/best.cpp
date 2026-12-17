// non-original: inferred std::unique_ptr/custom-deleter owning-element view; original template identity unproved.
#include <memory>
#include <new>
#include <utility>
struct IAllocator_415AEB00 {virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
class Heap {public:virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void free(void*);};
extern char g_0000000141A87F18[]; // 0x0000000141A87F18
struct Object_1406683D0 {virtual void Destroy(unsigned);};
void sub_00000001406683D0(Object_1406683D0**,Object_1406683D0**); // 0x00000001406683D0
struct Delete_140667050 {void operator()(Object_1406683D0* object)const {object->Destroy(0);((Heap*)g_0000000141A87F18)->free(object);}};
using Owned_140667050=std::unique_ptr<Object_1406683D0,Delete_140667050>;
static_assert(sizeof(Owned_140667050)==8,"owning-element layout");
struct Children_0000000140666FD0 {Object_1406683D0** ppData;unsigned long long nCount,nCapacity:63,bNotOwned:1;};
struct Object_0000000140666FD0 {char unknown[0x58];Children_0000000140666FD0 tChildren;};
__forceinline void Grow_140667050(Children_0000000140666FD0* p,unsigned long long extra){auto capacity=p->nCapacity,required=capacity+extra;if(required>capacity){auto half=p->nCapacity>>1;unsigned long long grow=extra;if(half+capacity>=required)grow=half;grow+=capacity;p->nCapacity=grow;auto a=sub_0000000140BB4BD0();auto fresh=(Owned_140667050*)a->Allocate(grow*8,16);auto out=fresh;auto old=(Owned_140667050*)p->ppData;for(auto q=old,end=q+p->nCount;q!=end;++q,++out)new(out)Owned_140667050(std::move(*q));sub_00000001406683D0(p->ppData,p->ppData+p->nCount);if(!p->bNotOwned){auto memory=p->ppData;auto a=sub_0000000140BB4BD0();a->Free(memory);}p->bNotOwned=0;p->ppData=(Object_1406683D0**)fresh;}}
__forceinline void Append_140667050(Children_0000000140666FD0* p,Owned_140667050&& value){auto old=(Owned_140667050*)p->ppData;unsigned long long index=&value-old;if(p->nCount==p->nCapacity){Grow_140667050(p,1);old=(Owned_140667050*)p->ppData;}if(index<p->nCount)new(old+p->nCount)Owned_140667050(std::move(old[index]));else new(old+p->nCount)Owned_140667050(std::move(value));++p->nCount;}
// Appends an owning child pointer and consumes its local ownership wrapper.
// 0x0000000140667050
void sub_0000000140667050(Object_0000000140666FD0* p,Object_1406683D0* child){if(child){Owned_140667050 value(child);Append_140667050(&p->tChildren,std::move(value));}}
