#include <intrin.h>
// Takes the owner's current state slot (activating it under the lock), refreshes two of its sub-messages, then
// resets the owner's pending state under the lock.
// non-original: memory-read phase completes the selected slot address before publishing active state.
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);

struct Element_140C87D40{char unknown[0x68];int state;char tail[4];};
struct SlotArray_140C87EF0{Element_140C87D40* data;long long count;};
void sub_0000000140C92DC0(SlotArray_140C87EF0* pSlots, unsigned long long nCount);   // 0x0000000140C92DC0
struct Owner_140C87D40{void* unknown;SlotArray_140C87EF0 slots;char gap[0x108-0x18];unsigned long long next;void* lock;bool active;Element_140C87D40* Current(){if(!slots.count)sub_0000000140C92DC0(&slots,2);return slots.data+next;}};
inline Element_140C87D40* Acquire_140C87D40(Owner_140C87D40* self){AcquireSRWLockExclusive(&self->lock);if(!self->slots.count)sub_0000000140C92DC0(&self->slots,2);decltype(self->Current()) slot;if(self->active)slot=self->slots.data+self->next;else{slot=self->Current();_ReadWriteBarrier();self->active=true;slot->state=1;}ReleaseSRWLockExclusive(&self->lock);return slot;}

struct Owner_140718AE0;
struct Message_140718AE0;
struct Message_140C82400;
struct sub_000000014073F6D0_Object;
Message_140718AE0* sub_0000000140718AE0(Owner_140718AE0* pThis);   // 0x0000000140718AE0
sub_000000014073F6D0_Object* sub_0000000140C82400(Message_140C82400* pThis);   // 0x0000000140C82400
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0
void sub_0000000140C97170(void* pState);   // 0x0000000140C97170
void sub_0000000140C8DF20(Owner_140C87D40* pOwner);   // 0x0000000140C8DF20

// 0x0000000140C87D40
void sub_0000000140C87D40(Owner_140C87D40* pOwner)
{
    Element_140C87D40* pSlot = Acquire_140C87D40(pOwner);
    sub_0000000140C95BF0(sub_0000000140718AE0((Owner_140718AE0*)pSlot));
    sub_0000000140C97170(sub_0000000140C82400((Message_140C82400*)pSlot));
    AcquireSRWLockExclusive(&pOwner->lock);
    sub_0000000140C8DF20(pOwner);
    pOwner->active = false;
    ReleaseSRWLockExclusive(&pOwner->lock);
}
