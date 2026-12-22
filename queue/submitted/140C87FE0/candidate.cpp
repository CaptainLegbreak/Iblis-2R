#include <intrin.h>
// Takes the owner's current state slot (activating it under the lock), refreshes two of its sub-messages, then
// resets the owner's pending state under the lock.
// non-original: memory-read phase completes the selected slot address before publishing active state.
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);

struct Element_140C87FE0{char unknown[0x30];int state;char tail[0x4];};
struct SlotArray_140C88190{Element_140C87FE0* data;long long count;};
void sub_0000000140C93030(SlotArray_140C88190* pSlots, unsigned long long nCount);   // 0x0000000140C93030
struct Owner_140C87FE0{void* unknown;SlotArray_140C88190 slots;char gap[0x108-0x18];unsigned long long next;void* lock;bool active;Element_140C87FE0* Current(){if(!slots.count)sub_0000000140C93030(&slots,4);return slots.data+next;}};
inline Element_140C87FE0* Acquire_140C87FE0(Owner_140C87FE0* self){AcquireSRWLockExclusive(&self->lock);if(!self->slots.count)sub_0000000140C93030(&self->slots,4);decltype(self->Current()) slot;if(self->active)slot=self->slots.data+self->next;else{slot=self->Current();_ReadWriteBarrier();self->active=true;slot->state=1;}ReleaseSRWLockExclusive(&self->lock);return slot;}

struct Message_1404E5770;
struct Message_140718AE0;
struct Owner_140718AE0;
struct sub_000000014073F6D0_Object;
Message_140718AE0* sub_0000000140718AE0(Owner_140718AE0* pThis);   // 0x0000000140718AE0
sub_000000014073F6D0_Object* sub_00000001404E5770(Message_1404E5770* pThis);   // 0x00000001404E5770
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0
void sub_0000000140C97170(void* pState);   // 0x0000000140C97170
void sub_0000000140C8E1A0(Owner_140C87FE0* pOwner);   // 0x0000000140C8E1A0

// 0x0000000140C87FE0
void sub_0000000140C87FE0(Owner_140C87FE0* pOwner)
{
    Element_140C87FE0* pSlot = Acquire_140C87FE0(pOwner);
    sub_0000000140C95BF0(sub_0000000140718AE0((Owner_140718AE0*)pSlot));
    sub_0000000140C97170(sub_00000001404E5770((Message_1404E5770*)pSlot));
    AcquireSRWLockExclusive(&pOwner->lock);
    sub_0000000140C8E1A0(pOwner);
    pOwner->active = false;
    ReleaseSRWLockExclusive(&pOwner->lock);
}
