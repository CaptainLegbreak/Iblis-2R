#include <intrin.h>
// Takes the owner's current state slot (activating it under the lock), refreshes two of its sub-messages, then
// resets the owner's pending state under the lock.
// non-original: memory-read phase completes the selected slot address before publishing active state.
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);

struct Element_140C0C410{char unknown[0x68];int state;char tail[4];};
struct Vector_140C17490{
    void Resize(unsigned long long nNewSize);   // 0x0000000140C17490
Element_140C0C410* data;long long count;};
struct Ring_140C125F0{
    void sub_0000000140C125F0();   // 0x0000000140C125F0
void* unknown;Vector_140C17490 slots;char gap[0x108-0x18];unsigned long long next;void* lock;bool active;Element_140C0C410* Current(){if(!slots.count)(&slots)->Resize(2);return slots.data+next;}};
inline Element_140C0C410* Acquire_140C0C410(Ring_140C125F0* self){AcquireSRWLockExclusive(&self->lock);if(!self->slots.count)(&self->slots)->Resize(2);decltype(self->Current()) slot;if(self->active)slot=self->slots.data+self->next;else{slot=self->Current();_ReadWriteBarrier();self->active=true;slot->state=1;}ReleaseSRWLockExclusive(&self->lock);return slot;}

struct Owner_1406A8DE0;
struct Message_1406A8DE0;
struct Message_140C06AD0;
struct sub_00000001406CF9D0_Msg;
Message_1406A8DE0* sub_00000001406A8DE0(Owner_1406A8DE0* pThis);   // 0x00000001406A8DE0
sub_00000001406CF9D0_Msg* sub_0000000140C06AD0(Message_140C06AD0* pThis);   // 0x0000000140C06AD0
void sub_0000000140C1A2C0(void* pState);   // 0x0000000140C1A2C0
void sub_0000000140C1B860(void* pState);   // 0x0000000140C1B860

// 0x0000000140C0C410
void sub_0000000140C0C410(Ring_140C125F0* pOwner)
{
    Element_140C0C410* pSlot = Acquire_140C0C410(pOwner);
    sub_0000000140C1A2C0(sub_00000001406A8DE0((Owner_1406A8DE0*)pSlot));
    sub_0000000140C1B860(sub_0000000140C06AD0((Message_140C06AD0*)pSlot));
    AcquireSRWLockExclusive(&pOwner->lock);
    pOwner->sub_0000000140C125F0();
    pOwner->active = false;
    ReleaseSRWLockExclusive(&pOwner->lock);
}
