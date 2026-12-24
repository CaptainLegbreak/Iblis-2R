#include <cstddef>
struct Registry{char unknown[0x30];unsigned* first;unsigned* last;char gap[0x20];unsigned freeHead;};
struct Component{void* object;char gap[0x18];unsigned state;};
struct Owner{char gap[0x18];unsigned entity;bool destroy;};
void* sub_000000014066B4D0(); // 0x000000014066B4D0
Component* sub_00000001404DD2E0(Registry*,unsigned); // 0x00000001404DD2E0
void sub_00000001404C5100(void*,int); // 0x00000001404C5100
struct Owner_140E80C40;
void sub_0000000140E80C40(Owner_140E80C40* pOwner);   // 0x0000000140E80C40
inline bool Valid(Registry* registry,unsigned entity){const std::size_t index=entity&0xfffff;auto first=registry->first;auto count=registry->last-first;return index<static_cast<std::size_t>(count)&&first[index]==entity;}
// Inferred game-owned entity component teardown; ordinary registry validity/destroy operations are inline.
// 0x00000001405A28A0
void sub_00000001405A28A0(Owner* self){auto registry=static_cast<Registry*>(sub_000000014066B4D0());unsigned entity=self->entity;unsigned index=entity&0xfffff;if(!Valid(registry,entity))return;auto component=sub_00000001404DD2E0(registry,entity);if(!component)return;if(self->destroy){component->state=0;entity=self->entity;sub_00000001404C5100(registry,entity);index=entity&0xfffff;registry->first[index]=((entity&0xfff00000)+0x100000)|registry->freeHead;registry->freeHead=index;return;}if(component->object)sub_0000000140E80C40((Owner_140E80C40*)component);}





