struct Child{virtual void Slot0();virtual void Slot1();virtual void Release();};
struct Allocator{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct Owner{void*gap[2];Allocator*allocator;};
struct Resource{void*gap;Child*primary;void*unknown10;void*buffer;Child*children[5];};
struct State{Owner*owner;Resource**slot;bool engaged;};
// Non-original nested resource-release model, observed five child pointers and allocatorbuffer/node frees.
// 0x00000001409D6090
void sub_00000001409D6090(State*self){if(self->engaged){auto owner=self->owner;auto resource=*self->slot;if(resource){if(resource->primary){resource->primary->Release();resource->primary=nullptr;}auto child=resource->children;unsigned long long count=5;do{if(*child){(*child)->Release();*child=nullptr;}++child;}while(--count);owner->allocator->Free(resource->buffer);owner->allocator->Free(resource);}}}

