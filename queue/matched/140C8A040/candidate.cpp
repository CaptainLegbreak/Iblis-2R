#include <intrin.h>
// non-original: memory-read phase completes the selected slot address before publishing active state.
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);
struct Slot_140C8A040{char unknown[0x60];int state;char tail[4];};
struct Pool140C89FE0{Slot_140C8A040* data;unsigned long long count;};
void sub_0000000140C94090(Pool140C89FE0*,long long); // 0x0000000140C94090
struct Owner_140C8A040{void* unknown;Pool140C89FE0 slots;char gap[0x78];unsigned long long next;void* lock;bool active;Slot_140C8A040* Current(){if(!slots.count)sub_0000000140C94090(&slots,1);return slots.data+next;}};
// Inferred locked lazy slot activation; actual canonical array/record layouts reused, next-slot index follows the checked current-slot field.
// 0x0000000140C8A040
Slot_140C8A040* sub_0000000140C8A040(Owner_140C8A040* self){AcquireSRWLockExclusive(&self->lock);if(!self->slots.count)sub_0000000140C94090(&self->slots,1);decltype(self->Current()) slot;if(self->active)slot=self->slots.data+self->next;else{slot=self->Current();_ReadWriteBarrier();self->active=true;slot->state=1;}ReleaseSRWLockExclusive(&self->lock);return slot;}


