#include <cstddef>
struct Registry{char prefix[0x30];unsigned* first;unsigned* last;char gap40[0x20];unsigned freeHead;};
struct Owner_140E80C40;struct Held{char gap[0x10];Owner_140E80C40* owner;};struct Object{Held* state;char gap8[0x18];unsigned flags,unk24;};
struct Request{char prefix[0x18];unsigned entity;bool destroy;};
Registry* sub_000000014066B4D0(void*); // 0x000000014066B4D0
// iblis: differs actual observed RCX context and pointer return, legacy void*() placeholder.
Object* sub_00000001404DD2E0(Registry*); // 0x00000001404DD2E0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_00000001404C5100(void*,int); // 0x00000001404C5100
// iblis: differs the same parameters, under the types this unit uses
void sub_0000000140E80C40(Owner_140E80C40*,int); // 0x0000000140E80C40
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
// Inferred game owner wrapper; generic registry erase remains opaque external call.
// 0x00000001408B6770
void sub_00000001408B6770(void* context,Request* request){auto registry=sub_000000014066B4D0(context);unsigned entity=request->entity;size_t index=entity&0xfffff;if(index<static_cast<size_t>(registry->last-registry->first)&&registry->first[index]==entity){auto object=sub_00000001404DD2E0(registry);if(object){if(request->destroy){object->flags=0;entity=request->entity;sub_00000001404C5100(registry,entity);unsigned erasedIndex=entity&0xfffff;registry->first[erasedIndex]=((entity&0xfff00000)+0x100000)|registry->freeHead;registry->freeHead=erasedIndex;}else if(auto held=object->state){if(auto owner=held->owner)sub_0000000140E80C40(owner,0);object->unk24=0;}}}}

