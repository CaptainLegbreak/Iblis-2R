#include <intrin.h>
// non-original: memory-read phase completes the selected slot address before publishing active state.
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);
struct Slot_1404E9250{char unknown[0x30];int state;char tail[4];};
struct Array_140C8BFB0{Slot_1404E9250* data;unsigned long long count;};
void sub_00000001404E9500(Array_140C8BFB0*,unsigned long long); // 0x00000001404E9500
struct Owner_1404E9250{void* unknown;Array_140C8BFB0 slots;char gap[0x80];unsigned long long next;void* lock;bool active;Slot_1404E9250* Current(){if(!slots.count)sub_00000001404E9500(&slots,2);return slots.data+next;}};
// Inferred locked lazy slot activation; actual canonical array/record layouts reused, next-slot index follows the checked current-slot field.
// 0x00000001404E9250
Slot_1404E9250* sub_00000001404E9250(Owner_1404E9250* self){AcquireSRWLockExclusive(&self->lock);if(!self->slots.count)sub_00000001404E9500(&self->slots,2);decltype(self->Current()) slot;if(self->active)slot=self->slots.data+self->next;else{slot=self->Current();_ReadWriteBarrier();self->active=true;slot->state=1;}ReleaseSRWLockExclusive(&self->lock);return slot;}

