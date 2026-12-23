#include <intrin.h>
// non-original: memory-read phase completes the selected slot address before publishing active state.
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);
struct Slot_14068FF20{char unknown[0x30];int state;char tail[4];};
struct MessageVector_140690300{
    void Resize(unsigned long long nNewSize);   // 0x0000000140690300
Slot_14068FF20* data;unsigned long long count;};
struct Owner_14068FF20{void* unknown;MessageVector_140690300 slots;char gap[0x1D0];unsigned long long next;void* lock;bool active;Slot_14068FF20* Current(){if(!slots.count)(&slots)->Resize(8);return slots.data+next;}};
// Inferred locked lazy slot activation; actual canonical array/record layouts reused, next-slot index follows the checked current-slot field.
// 0x000000014068FF20
Slot_14068FF20* sub_000000014068FF20(Owner_14068FF20* self){AcquireSRWLockExclusive(&self->lock);if(!self->slots.count)(&self->slots)->Resize(8);decltype(self->Current()) slot;if(self->active)slot=self->slots.data+self->next;else{slot=self->Current();_ReadWriteBarrier();self->active=true;slot->state=1;}ReleaseSRWLockExclusive(&self->lock);return slot;}



