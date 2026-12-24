#include <intrin.h>
// non-original: memory-read phase completes the selected slot address before publishing active state.
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);
struct Slot_140C0E710{char unknown[0x60];int state;char tail[4];};
struct MessageVector_140C18760{
    void Resize(unsigned long long nNewSize);   // 0x0000000140C18760
Slot_140C0E710* data;unsigned long long count;};
struct Owner_140C0E710{void* unknown;MessageVector_140C18760 slots;char gap[0x78];unsigned long long next;void* lock;bool active;Slot_140C0E710* Current(){if(!slots.count)(&slots)->Resize(1);return slots.data+next;}};
// Inferred locked lazy slot activation; actual canonical array/record layouts reused, next-slot index follows the checked current-slot field.
// 0x0000000140C0E710
Slot_140C0E710* sub_0000000140C0E710(Owner_140C0E710* self){AcquireSRWLockExclusive(&self->lock);if(!self->slots.count)(&self->slots)->Resize(1);decltype(self->Current()) slot;if(self->active)slot=self->slots.data+self->next;else{slot=self->Current();_ReadWriteBarrier();self->active=true;slot->state=1;}ReleaseSRWLockExclusive(&self->lock);return slot;}


