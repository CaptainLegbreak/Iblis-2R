#include <intrin.h>
// non-original: memory-read phase completes the selected slot address before publishing active state.
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);
struct Slot_140C873D0{char unknown[0x30];int state;char tail[4];};
struct SlotArray_140C873D0{Slot_140C873D0* data;unsigned long long count;};
void sub_000000014006A7D0(SlotArray_140C873D0*,unsigned long long); // 0x000000014006A7D0
struct Owner_140069780{void* unknown;SlotArray_140C873D0 slots;char gap[0x240];unsigned long long next;void* lock;bool active;Slot_140C873D0* Current(){if(!slots.count)sub_000000014006A7D0(&slots,10);return slots.data+next;}};
// Inferred locked lazy slot activation; actual canonical array/record layouts reused, next-slot index follows the checked current-slot field.
// 0x0000000140069780
Slot_140C873D0* sub_0000000140069780(Owner_140069780* self){AcquireSRWLockExclusive(&self->lock);if(!self->slots.count)sub_000000014006A7D0(&self->slots,10);decltype(self->Current()) slot;if(self->active)slot=self->slots.data+self->next;else{slot=self->Current();_ReadWriteBarrier();self->active=true;slot->state=1;}ReleaseSRWLockExclusive(&self->lock);return slot;}
