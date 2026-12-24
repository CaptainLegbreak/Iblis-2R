inline unsigned char Flag_140920AD0(unsigned char old,int flag){if(old==2)return (unsigned char)(flag|2);return (unsigned char)flag;}
struct Context_140920AD0;
void sub_000000014090DBF0(void*,Context_140920AD0*,unsigned char); // 0x14090DBF0
// iblis: differs this unit's own view of the types; same registers and sizes
struct Resource_140920AD0{char pad[8];void*handle;};struct ResourceLink_140920AD0{char pad[0x68];Resource_140920AD0*resource;};struct Pipeline_140920AD0{void*pad;ResourceLink_140920AD0*link;void*a,*b,*c;};
struct Buffer_140920AD0{unsigned count;};struct Slot_140920AD0{void*handle;char pad[8];unsigned char active,type;char tail[30];};
struct Device_140920AD0;struct DeviceVtbl_140920AD0{void*slots[89];void(*Finish)(Device_140920AD0*,int);};struct Device_140920AD0{DeviceVtbl_140920AD0*vtbl;};struct Root2_140920AD0{char pad[32];Device_140920AD0 device;};struct Root_140920AD0{void*pad;Root2_140920AD0*root;};struct Context_140920AD0{Root_140920AD0*root;};
// non-original: inferred pipeline resource/slot/context views from observed member accesses.
// 0x140920AD0
void sub_0000000140920AD0(Pipeline_140920AD0*p,Context_140920AD0*context,Buffer_140920AD0*buffer){auto handle=p->link->resource->handle;unsigned n=buffer->count;auto slot=(Slot_140920AD0*)buffer+(unsigned long long)n+1;
    [&]() -> void
    {
        buffer->count=n+1;slot->handle=handle;slot->active=1;slot->type=Flag_140920AD0(slot->type,1);sub_000000014090DBF0(p->a,context,9);sub_000000014090DBF0(p->b,context,1);sub_000000014090DBF0(p->c,context,1);auto d=&context->root->root->device;d->vtbl->Finish(d,0);
    }();
}
