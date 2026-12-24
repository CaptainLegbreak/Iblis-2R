
## 2r-lanes0406-esk (esk), 2026-12-16 22:37:06

Locked resource arena slice allocation417 B. Baseline weak16B status418 with GS/frame70; actual member virtual Create and descriptor pointer-bearing ABI view409 noGS; conditional end accumulation415. Native hiddenRDX status is8 B (observed slot gap30..38), immediate discriminator through returnedRAX: union opaque8B result fixes frame50 and all virtual call setup, source398. Initial offset vs uninitialized offset both398; end conditional404; explicit output-pointer ABI also398, reverted. Native initial persistent zeroR15 and offsetR10; ours offsetEDI persistent across allocation path, zero created later, contextRBP vsnativeRSI. Node ctor ordering differs. Need actual Arena/Slice/nullable-size helper definitions, not invented unused fields. Explicit ABI type views labelled; no exact claim.

Original-image compatibility provenance: mandatory guarded runner, original image SHA256 88ea02724b7681cdeb79706de7f5af45e33e7306b2a8251c83086fbaba821e4c; recovered105-page ranges excluded. No game execution or direct compiler.

```cpp
#include <new>
struct _RTL_SRWLOCK {void* Ptr;};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
struct Link_00000001409A2310 {Link_00000001409A2310 *pNext,*pPrev;};
struct Lists_00000001409A2310 {_RTL_SRWLOCK tLock;char aUnk08[32];Link_00000001409A2310 aLists[3];unsigned nCurrent;};
void sub_00000001409A2310(Lists_00000001409A2310*,Link_00000001409A2310*); // 0x00000001409A2310
struct Allocator_1409A2380 {virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
// Non-original overlapping ABI view includes the opaque descriptor payload pointer.
#pragma pack(push,4)
struct Descriptor_1409A2380 {bool flag;union {unsigned long long flags;void* opaque;};unsigned size,reserved;};
#pragma pack(pop)
// Non-original opaque eight-byte result view: its low byte is the failure discriminator.
union Status_1409A2380 {bool failed;void* detail;};
struct Device_1409A2380;
// Non-original explicit ABI interface; observed slots return a status aggregate and mapped address.
struct Device_1409A2380 {virtual void Slot0();virtual void Slot1();virtual Status_1409A2380 Create(Descriptor_1409A2380*,unsigned char,unsigned long long*);virtual void Slot3();virtual void Slot4();virtual void Slot5();virtual void Slot6();virtual void Slot7();virtual void Slot8();virtual void Slot9();virtual void Slot10();virtual void Slot11();virtual void Slot12();virtual void* Map(unsigned long long,unsigned,unsigned);void* unknown8;Allocator_1409A2380* allocator;};
struct Node_1409A2380 : Link_00000001409A2310 {unsigned long long handle;unsigned used,padding;char* mapped;Node_1409A2380(){pNext=this;pPrev=this;handle=0;mapped=nullptr;used=0;padding=0;}};
struct Context_1409A2380 {_RTL_SRWLOCK lock;Device_1409A2380* device;Link_00000001409A2310 freeList;unsigned freeCount;char unknown24[0x60-0x24];unsigned capacity,allocated;};
struct Slice_1409A2380 {unsigned long long handle;char* data;unsigned offset,size;};
struct Owner_1409A2380 {Context_1409A2380* context;Node_1409A2380* current;Slice_1409A2380 Allocate(unsigned,unsigned);};
// 0x00000001409A2380
Slice_1409A2380 Owner_1409A2380::Allocate(unsigned size,unsigned alignment){auto node=current;auto ctx=context;unsigned offset;if(node){offset=node->used+alignment-1;offset-=offset%alignment;const unsigned zero=0;const unsigned& bytes=size?size:zero;unsigned end=offset+bytes;if(end<=ctx->capacity)goto available;}AcquireSRWLockExclusive(&ctx->lock);node=(Node_1409A2380*)ctx->freeList.pNext;if(node!=&ctx->freeList){node->pPrev->pNext=node->pNext;node->pNext->pPrev=node->pPrev;node->pPrev=node;node->pNext=node;--ctx->freeCount;}else{unsigned long long handle;Descriptor_1409A2380 desc={false,{0x1007},ctx->capacity,0};auto device=ctx->device;if(device->Create(&desc,9,&handle).failed){ReleaseSRWLockExclusive(&ctx->lock);Slice_1409A2380 empty;empty.handle=0;empty.data=nullptr;empty.offset=0;empty.size=0;return empty;}node=(Node_1409A2380*)ctx->device->allocator->Allocate(40,8);new(node)Node_1409A2380;node->handle=handle;device=ctx->device;node->mapped=(char*)device->Map(handle,0,0);++ctx->allocated;}node->used=0;ReleaseSRWLockExclusive(&ctx->lock);if(current)sub_00000001409A2310((Lists_00000001409A2310*)context,current);current=node;offset=0;available:Slice_1409A2380 result;result.offset=offset;node->used=offset+size;result.handle=node->handle;result.data=node->mapped+offset;result.size=size;return result;}

```
