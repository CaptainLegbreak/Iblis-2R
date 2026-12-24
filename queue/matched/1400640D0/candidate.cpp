#include <intrin.h>
// non-original: memory-read phase completes the selected slot address before publishing active state.
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);
struct Slot_140C0B710{char unknown[0x30];int state;char tail[4];};
struct Array_140064DA0{
    void Resize(unsigned long long nNewSize);   // 0x0000000140064DA0
Slot_140C0B710* data;unsigned long long count;};
struct Owner_1400640D0{void* unknown;Array_140064DA0 slots;char gap[0x240];unsigned long long next;void* lock;bool active;Slot_140C0B710* Current(){if(!slots.count)(&slots)->Resize(10);return slots.data+next;}};
// Inferred locked lazy slot activation; actual canonical array/record layouts reused, next-slot index follows the checked current-slot field.
// 0x00000001400640D0
Slot_140C0B710* sub_00000001400640D0(Owner_1400640D0* self){AcquireSRWLockExclusive(&self->lock);if(!self->slots.count)(&self->slots)->Resize(10);decltype(self->Current()) slot;if(self->active)slot=self->slots.data+self->next;else{slot=self->Current();_ReadWriteBarrier();self->active=true;slot->state=1;}ReleaseSRWLockExclusive(&self->lock);return slot;}

