struct Registry{char prefix[0x30];unsigned* data;char gap38[0x28];unsigned freeHead;};
void sub_00000001405339A0(void*,int); // 0x00000001405339A0
struct Owner{void* unknown;Registry* registry;unsigned* data;unsigned long long size;};
inline void Destroy(Registry* registry,unsigned id){sub_00000001405339A0(registry,id);unsigned index=id&0xfffff;registry->data[index]=((id&0xfff00000)+0x100000)|registry->freeHead;registry->freeHead=index;}
// Inferred game pending-entity owner clear; generic middleware erase remains opaque.
// 0x00000001406E6380
void sub_00000001406E6380(Owner* self){auto first=self->data;auto last=first+self->size;while(first!=last){Destroy(self->registry,*first);++first;}self->size=0;}
