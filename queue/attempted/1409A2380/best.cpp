void* operator new(unsigned long long,void* p){return p;}
struct _RTL_SRWLOCK {void* Ptr;};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
struct Link_00000001409A2310 {Link_00000001409A2310 *pNext,*pPrev;};
struct Lists_00000001409A2310 {_RTL_SRWLOCK tLock;char aUnk08[32];Link_00000001409A2310 aLists[3];unsigned nCurrent;};
void sub_00000001409A2310(Lists_00000001409A2310*,Link_00000001409A2310*); // 0x00000001409A2310
struct Allocator_1409A2380 {virtual void Slot0();virtual void* Allocate(unsigned long long,unsigned long long);};
struct Descriptor_1409A2380 {bool flag;unsigned type,flags,size,reserved;};
struct Status_1409A2380 {bool failed;unsigned long long detail;};
struct Device_1409A2380;
// Non-original explicit ABI interface; observed slots return a status aggregate and mapped address.
struct DeviceTable_1409A2380 {void* unused0[2];Status_1409A2380(*Create)(Device_1409A2380*,Descriptor_1409A2380*,unsigned char,unsigned long long*);void* unused18[10];void*(*Map)(Device_1409A2380*,unsigned long long,unsigned,unsigned);};
struct Device_1409A2380 {DeviceTable_1409A2380* table;void* unknown8;Allocator_1409A2380* allocator;};
struct Node_1409A2380 : Link_00000001409A2310 {unsigned long long handle;unsigned used,padding;char* mapped;Node_1409A2380(){pNext=this;pPrev=this;handle=0;mapped=nullptr;used=0;padding=0;}};
struct Context_1409A2380 {_RTL_SRWLOCK lock;Device_1409A2380* device;Link_00000001409A2310 freeList;unsigned freeCount;char unknown24[0x60-0x24];unsigned capacity,allocated;};
struct Slice_1409A2380 {unsigned long long handle;char* data;unsigned offset,size;};
struct Owner_1409A2380 {Context_1409A2380* context;Node_1409A2380* current;Slice_1409A2380 Allocate(unsigned,unsigned);};
// 0x00000001409A2380
Slice_1409A2380 Owner_1409A2380::Allocate(unsigned size,unsigned alignment){auto node=current;auto ctx=context;unsigned offset=0;if(node){offset=node->used+alignment-1;offset-=offset%alignment;if(offset+(size?size:0)<=ctx->capacity)goto available;}AcquireSRWLockExclusive(&ctx->lock);node=(Node_1409A2380*)ctx->freeList.pNext;if(node!=&ctx->freeList){node->pPrev->pNext=node->pNext;node->pNext->pPrev=node->pPrev;node->pPrev=node;node->pNext=node;--ctx->freeCount;}else{unsigned long long handle;Descriptor_1409A2380 desc={false,0x1007,0,ctx->capacity,0};auto device=ctx->device;auto status=device->table->Create(device,&desc,9,&handle);if(status.failed){ReleaseSRWLockExclusive(&ctx->lock);return {};}node=(Node_1409A2380*)ctx->device->allocator->Allocate(40,8);new(node)Node_1409A2380;node->handle=handle;device=ctx->device;node->mapped=(char*)device->table->Map(device,handle,0,0);++ctx->allocated;}node->used=0;ReleaseSRWLockExclusive(&ctx->lock);if(current)sub_00000001409A2310((Lists_00000001409A2310*)context,current);current=node;offset=0;available:node->used=offset+size;Slice_1409A2380 result;result.offset=offset;result.handle=node->handle;result.data=node->mapped+offset;result.size=size;return result;}
