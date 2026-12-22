inline unsigned char Flag_1409936A0(unsigned char old,int flag){if(old==2)return (unsigned char)(flag|2);return (unsigned char)flag;}
struct Context_1409936A0;
void sub_0000000140980790(void*,Context_1409936A0*,unsigned char); // 0x140980790
// iblis: differs this unit's own view of the types; same registers and sizes
struct Resource_1409936A0{char pad[8];void*handle;};struct ResourceLink_1409936A0{char pad[0x68];Resource_1409936A0*resource;};struct Pipeline_1409936A0{void*pad;ResourceLink_1409936A0*link;void*a,*b,*c;};
struct Buffer_1409936A0{unsigned count;};struct Slot_1409936A0{void*handle;char pad[8];unsigned char active,type;char tail[30];};
struct Device_1409936A0;struct DeviceVtbl_1409936A0{void*slots[89];void(*Finish)(Device_1409936A0*,int);};struct Device_1409936A0{DeviceVtbl_1409936A0*vtbl;};struct Root2_1409936A0{char pad[32];Device_1409936A0 device;};struct Root_1409936A0{void*pad;Root2_1409936A0*root;};struct Context_1409936A0{Root_1409936A0*root;};
// non-original: inferred pipeline resource/slot/context views from observed member accesses.
// 0x1409936A0
void sub_00000001409936A0(Pipeline_1409936A0*p,Context_1409936A0*context,Buffer_1409936A0*buffer){auto handle=p->link->resource->handle;unsigned n=buffer->count;auto slot=(Slot_1409936A0*)buffer+(unsigned long long)n+1;
    [&]() -> void
    {
        buffer->count=n+1;slot->handle=handle;slot->active=1;slot->type=Flag_1409936A0(slot->type,1);sub_0000000140980790(p->a,context,9);sub_0000000140980790(p->b,context,1);sub_0000000140980790(p->c,context,1);auto d=&context->root->root->device;d->vtbl->Finish(d,0);
    }();
}
