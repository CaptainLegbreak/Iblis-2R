#include <intrin.h>
// non-original: memory-read phase completes the selected slot address before publishing active state.
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);
struct Slot_14049C970{char unknown[0x30];int state;char tail[4];};
struct Array_14049CC20{
    void Resize(unsigned long long nNewSize);   // 0x000000014049CC20
Slot_14049C970* data;unsigned long long count;};
struct Owner_14049C970{void* unknown;Array_14049CC20 slots;char gap[0x80];unsigned long long next;void* lock;bool active;Slot_14049C970* Current(){if(!slots.count)(&slots)->Resize(2);return slots.data+next;}};
// Inferred locked lazy slot activation; actual canonical array/record layouts reused, next-slot index follows the checked current-slot field.
// 0x000000014049C970
Slot_14049C970* sub_000000014049C970(Owner_14049C970* self){AcquireSRWLockExclusive(&self->lock);if(!self->slots.count)(&self->slots)->Resize(2);decltype(self->Current()) slot;if(self->active)slot=self->slots.data+self->next;else{slot=self->Current();_ReadWriteBarrier();self->active=true;slot->state=1;}ReleaseSRWLockExclusive(&self->lock);return slot;}

