void* operator new(unsigned long long,void* p){return p;}
struct _RTL_SRWLOCK {void* Ptr;};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
struct Link_0000000140A14F20 {Link_0000000140A14F20 *pNext,*pPrev;};
struct Lists_0000000140A14F20 {_RTL_SRWLOCK tLock;char aUnk08[32];Link_0000000140A14F20 aLists[3];unsigned nCurrent;};
void sub_0000000140A14F20(Lists_0000000140A14F20*,Link_0000000140A14F20*); // 0x0000000140A14F20
struct Allocator_140A14F90 {virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
struct Descriptor_140A14F90 {bool flag;unsigned type,flags,size,reserved;};
struct Status_140A14F90 {bool failed;unsigned long long detail;};
struct Device_140A14F90;
// Non-original explicit ABI interface; observed slots return a status aggregate and mapped address.
struct DeviceTable_140A14F90 {void* unused0[2];Status_140A14F90(*Create)(Device_140A14F90*,Descriptor_140A14F90*,unsigned char,unsigned long long*);void* unused18[10];void*(*Map)(Device_140A14F90*,unsigned long long,unsigned,unsigned);};
struct Device_140A14F90 {DeviceTable_140A14F90* table;void* unknown8;Allocator_140A14F90* allocator;};
struct Node_140A14F90 : Link_0000000140A14F20 {unsigned long long handle;unsigned used,padding;char* mapped;Node_140A14F90(){pNext=this;pPrev=this;handle=0;mapped=nullptr;used=0;padding=0;}};
struct Context_140A14F90 {_RTL_SRWLOCK lock;Device_140A14F90* device;Link_0000000140A14F20 freeList;unsigned freeCount;char unknown24[0x60-0x24];unsigned capacity,allocated;};
struct Slice_140A14F90 {unsigned long long handle;char* data;unsigned offset,size;};
struct Owner_140A14F90 {Context_140A14F90* context;Node_140A14F90* current;Slice_140A14F90 Allocate(unsigned,unsigned);};
// 0x0000000140A14F90
Slice_140A14F90 Owner_140A14F90::Allocate(unsigned size,unsigned alignment){auto node=current;auto ctx=context;unsigned offset=0;if(node){offset=node->used+alignment-1;offset-=offset%alignment;if(offset+(size?size:0)<=ctx->capacity)goto available;}AcquireSRWLockExclusive(&ctx->lock);node=(Node_140A14F90*)ctx->freeList.pNext;if(node!=&ctx->freeList){node->pPrev->pNext=node->pNext;node->pNext->pPrev=node->pPrev;node->pPrev=node;node->pNext=node;--ctx->freeCount;}else{unsigned long long handle;Descriptor_140A14F90 desc={false,0x1007,0,ctx->capacity,0};auto device=ctx->device;auto status=device->table->Create(device,&desc,9,&handle);if(status.failed){ReleaseSRWLockExclusive(&ctx->lock);return {};}node=(Node_140A14F90*)ctx->device->allocator->Allocate(40,8);new(node)Node_140A14F90;node->handle=handle;device=ctx->device;node->mapped=(char*)device->table->Map(device,handle,0,0);++ctx->allocated;}node->used=0;ReleaseSRWLockExclusive(&ctx->lock);if(current)sub_0000000140A14F20((Lists_0000000140A14F20*)context,current);current=node;offset=0;available:node->used=offset+size;Slice_140A14F90 result;result.offset=offset;result.handle=node->handle;result.data=node->mapped+offset;result.size=size;return result;}
