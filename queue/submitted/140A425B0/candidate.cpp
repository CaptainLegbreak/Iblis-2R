struct Child{virtual void Slot0();virtual void Slot1();virtual void Release();};
struct Allocator{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct Owner{void*gap[2];Allocator*allocator;};
struct Resource{void*gap;Child*primary;void*unknown10;void*buffer;Child*children[5];};
// Non-original nested resource-release model, observed five child pointers and allocatorbuffer/node frees.
// 0x0000000140A425B0
void sub_0000000140A425B0(Owner*owner,Resource*resource){if(resource){if(resource->primary){resource->primary->Release();resource->primary=nullptr;}auto child=resource->children;unsigned long long count=5;do{if(*child){(*child)->Release();*child=nullptr;}++child;}while(--count);owner->allocator->Free(resource->buffer);owner->allocator->Free(resource);}}

