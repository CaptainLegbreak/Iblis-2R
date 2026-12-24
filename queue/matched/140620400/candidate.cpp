#include <intrin.h>
// non-original: memory-read phase completes the selected slot address before publishing active state.
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);
struct Slot_140620400{char unknown[0x30];int state;char tail[4];};
struct MessageVector_1406207E0{
    void Resize(unsigned long long nNewSize);   // 0x00000001406207E0
Slot_140620400* data;unsigned long long count;};
struct Owner_140620400{void* unknown;MessageVector_1406207E0 slots;char gap[0x1D0];unsigned long long next;void* lock;bool active;Slot_140620400* Current(){if(!slots.count)(&slots)->Resize(8);return slots.data+next;}};
// Inferred locked lazy slot activation; actual canonical array/record layouts reused, next-slot index follows the checked current-slot field.
// 0x0000000140620400
Slot_140620400* sub_0000000140620400(Owner_140620400* self){AcquireSRWLockExclusive(&self->lock);if(!self->slots.count)(&self->slots)->Resize(8);decltype(self->Current()) slot;if(self->active)slot=self->slots.data+self->next;else{slot=self->Current();_ReadWriteBarrier();self->active=true;slot->state=1;}ReleaseSRWLockExclusive(&self->lock);return slot;}



