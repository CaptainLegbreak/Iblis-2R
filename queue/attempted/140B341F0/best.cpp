#include <intrin.h>
struct Ref{void**vtable;long count;};struct Entry{void*key;Ref*ref;};struct Allocator{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct Owner{unsigned*heads;Entry*entries;void*extra;Allocator*allocator;unsigned capacity,count;Entry&operator[](unsigned i){return entries[i];}};
inline void DestroyEntry(Entry*entry){auto p=entry->ref;if(p&&_InterlockedExchangeAdd(&p->count,-1)==1)reinterpret_cast<void(*)(Ref*)>(p->vtable[1])(p);}
// Inferred hash storage teardown with actual index loop and intrusive ownership releases.
// 0x0000000140B341F0
void sub_0000000140B341F0(Owner*self){if(self->heads){for(unsigned i=0;i<self->capacity;++i)self->heads[i]=~0u;}for(unsigned i=0;i<self->count;++i){DestroyEntry(self->entries+i);}self->count=0;self->allocator->Free(self->heads);self->allocator->Free(self->entries);self->allocator->Free(self->extra);}


