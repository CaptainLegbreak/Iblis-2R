#include <intrin.h>
// Takes the owner's current state slot (activating it under the lock), refreshes one sub-message, then
// resets the owner's pending state under the lock.
// non-original: memory-read phase completes the selected slot address before publishing active state.
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);

struct Element_140C0FEE0{char unknown[0x28];int state;char tail[0x4];};
struct MessageVector_140C18FB0{Element_140C0FEE0* data;long long count;void Resize(unsigned long long nNewSize);};   // 0x0000000140C18FB0
struct Ring_140C158A0{
    void sub_0000000140C158A0();   // 0x0000000140C158A0
void* unknown;MessageVector_140C18FB0 slots;char gap[0x58-0x18];unsigned long long next;void* lock;bool active;Element_140C0FEE0* Current(){if(!slots.count)slots.Resize(1);return slots.data+next;}};
inline Element_140C0FEE0* Acquire_140C0FEE0(Ring_140C158A0* self){AcquireSRWLockExclusive(&self->lock);if(!self->slots.count)self->slots.Resize(1);decltype(self->Current()) slot;if(self->active)slot=self->slots.data+self->next;else{slot=self->Current();_ReadWriteBarrier();self->active=true;slot->state=1;}ReleaseSRWLockExclusive(&self->lock);return slot;}

struct Message_1406A8DE0;
struct Owner_1406A8DE0;
Message_1406A8DE0* sub_00000001406A8DE0(Owner_1406A8DE0* pThis);   // 0x00000001406A8DE0
void sub_0000000140C1A2C0(void* pState);   // 0x0000000140C1A2C0

// 0x0000000140C0FEE0
void sub_0000000140C0FEE0(Ring_140C158A0* pOwner)
{
    Element_140C0FEE0* pSlot = Acquire_140C0FEE0(pOwner);
    sub_0000000140C1A2C0(sub_00000001406A8DE0((Owner_1406A8DE0*)pSlot));
    AcquireSRWLockExclusive(&pOwner->lock);
    pOwner->sub_0000000140C158A0();
    pOwner->active = false;
    ReleaseSRWLockExclusive(&pOwner->lock);
}
