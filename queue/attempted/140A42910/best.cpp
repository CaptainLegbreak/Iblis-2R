struct IAllocator_415AEB00{virtual void S0();virtual void S1();virtual void S2();virtual void S3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Resource{void*prefix;void*value;void*cookie;void*data;unsigned long long size;long long capacity;unsigned flags,count;void*payload;};
struct Description{unsigned char kind,subtype;unsigned count;void*payload;};struct Owner;
using Callback=void(*)(void*,Owner*,Description*,void**);
struct Owner{char gap0[0x10];IAllocator_415AEB00*allocator;char gap18[0x2A8];Callback callback;};
// 0x0000000140A42910
void sub_0000000140A42910(Owner*self,Resource*resource){if(!resource)return;// non-original: local descriptor alignment follows observed16-byte-aligned stack20; no additional members or assumed copied extent.
alignas(16) Description desc;desc.kind=static_cast<unsigned char>(resource->flags)&3;desc.subtype=static_cast<unsigned char>(resource->flags>>2)&15;desc.count=resource->count;desc.payload=resource->payload;if(self->callback)self->callback(resource->cookie,self,&desc,&resource->value);auto allocator=self->allocator;if(resource->capacity>=0){auto data=resource->data;sub_0000000140BB4BD0()->Free(data);resource->data=nullptr;}allocator->Free(resource);}

