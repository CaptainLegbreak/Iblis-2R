#include <intrin.h>
// Takes the owner's current state slot (activating it under the lock), refreshes one sub-message, then
// resets the owner's pending state under the lock.
// non-original: memory-read phase completes the selected slot address before publishing active state.
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);

struct Element_140C8B810{char unknown[0x28];int state;char tail[0x4];};
struct MessageVector_140C948E0{Element_140C8B810* data;long long count;void Resize(unsigned long long nNewSize);};   // 0x0000000140C948E0
struct Owner_140C8B810{void* unknown;MessageVector_140C948E0 slots;char gap[0x58-0x18];unsigned long long next;void* lock;bool active;Element_140C8B810* Current(){if(!slots.count)slots.Resize(1);return slots.data+next;}};
inline Element_140C8B810* Acquire_140C8B810(Owner_140C8B810* self){AcquireSRWLockExclusive(&self->lock);if(!self->slots.count)self->slots.Resize(1);decltype(self->Current()) slot;if(self->active)slot=self->slots.data+self->next;else{slot=self->Current();_ReadWriteBarrier();self->active=true;slot->state=1;}ReleaseSRWLockExclusive(&self->lock);return slot;}

struct Message_140718AE0;
struct Owner_140718AE0;
Message_140718AE0* sub_0000000140718AE0(Owner_140718AE0* pThis);   // 0x0000000140718AE0
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0
void sub_0000000140C911D0(Owner_140C8B810* pOwner);   // 0x0000000140C911D0

// 0x0000000140C8B810
void sub_0000000140C8B810(Owner_140C8B810* pOwner)
{
    Element_140C8B810* pSlot = Acquire_140C8B810(pOwner);
    sub_0000000140C95BF0(sub_0000000140718AE0((Owner_140718AE0*)pSlot));
    AcquireSRWLockExclusive(&pOwner->lock);
    sub_0000000140C911D0(pOwner);
    pOwner->active = false;
    ReleaseSRWLockExclusive(&pOwner->lock);
}
