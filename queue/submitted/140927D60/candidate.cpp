#include <cstddef>
struct Registry{char prefix[0x30];unsigned* first;unsigned* last;char gap40[0x20];unsigned freeHead;};
struct Object{void* state;char gap8[0x18];unsigned flags;};
struct Request{char prefix[0x18];unsigned entity;bool destroy;};
Registry* sub_00000001406DB100(void*); // 0x00000001406DB100
// iblis: differs actual observed RCX context and pointer return, legacy void*() placeholder.
Object* sub_000000014054BB00(Registry*); // 0x000000014054BB00
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_00000001405339A0(void*,int); // 0x00000001405339A0
void sub_0000000140905830(Object*); // 0x0000000140905830
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
// Inferred game owner wrapper; generic registry erase remains opaque external call.
// 0x0000000140927D60
void sub_0000000140927D60(void* context,Request* request){auto registry=sub_00000001406DB100(context);unsigned entity=request->entity;size_t index=entity&0xfffff;if(index<static_cast<size_t>(registry->last-registry->first)&&registry->first[index]==entity){auto object=sub_000000014054BB00(registry);if(object){if(request->destroy){object->flags=0;entity=request->entity;sub_00000001405339A0(registry,entity);unsigned erasedIndex=entity&0xfffff;registry->first[erasedIndex]=((entity&0xfff00000)+0x100000)|registry->freeHead;registry->freeHead=erasedIndex;}else if(object->state)sub_0000000140905830(object);}}}

