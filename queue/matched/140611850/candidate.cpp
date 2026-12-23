#include <cstddef>
struct Registry{char unknown[0x30];unsigned* first;unsigned* last;char gap[0x20];unsigned freeHead;};
struct Component{void* object;char gap[0x18];unsigned state;};
struct Owner{char gap[0x18];unsigned entity;bool destroy;};
void* sub_00000001406DB100(); // 0x00000001406DB100
Component* sub_000000014054BB00(Registry*,unsigned); // 0x000000014054BB00
void sub_00000001405339A0(void*,int); // 0x00000001405339A0
struct Owner_140905830;
void sub_0000000140905830(Owner_140905830* pOwner);   // 0x0000000140905830
inline bool Valid(Registry* registry,unsigned entity){const std::size_t index=entity&0xfffff;auto first=registry->first;auto count=registry->last-first;return index<static_cast<std::size_t>(count)&&first[index]==entity;}
// Inferred game-owned entity component teardown; ordinary registry validity/destroy operations are inline.
// 0x0000000140611850
void sub_0000000140611850(Owner* self){auto registry=static_cast<Registry*>(sub_00000001406DB100());unsigned entity=self->entity;unsigned index=entity&0xfffff;if(!Valid(registry,entity))return;auto component=sub_000000014054BB00(registry,entity);if(!component)return;if(self->destroy){component->state=0;entity=self->entity;sub_00000001405339A0(registry,entity);index=entity&0xfffff;registry->first[index]=((entity&0xfff00000)+0x100000)|registry->freeHead;registry->freeHead=index;return;}if(component->object)sub_0000000140905830((Owner_140905830*)component);}





