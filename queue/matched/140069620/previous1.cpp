#include <intrin.h>
// non-original: memory-read phase completes the selected slot address before publishing active state.
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);
struct Slot_140C87040{char unknown[0x30];int state;char tail[4];};
struct SlotArray_140C87040{Slot_140C87040* data;unsigned long long count;};
void sub_000000014006A3D0(SlotArray_140C87040*,unsigned long long); // 0x000000014006A3D0
struct Owner_140069620{void* unknown;SlotArray_140C87040 slots;char gap[0x240];unsigned long long next;void* lock;bool active;Slot_140C87040* Current(){if(!slots.count)sub_000000014006A3D0(&slots,10);return slots.data+next;}};
// Inferred locked lazy slot activation; actual canonical array/record layouts reused, next-slot index follows the checked current-slot field.
// 0x0000000140069620
Slot_140C87040* sub_0000000140069620(Owner_140069620* self){AcquireSRWLockExclusive(&self->lock);if(!self->slots.count)sub_000000014006A3D0(&self->slots,10);decltype(self->Current()) slot;if(self->active)slot=self->slots.data+self->next;else{slot=self->Current();_ReadWriteBarrier();self->active=true;slot->state=1;}ReleaseSRWLockExclusive(&self->lock);return slot;}

