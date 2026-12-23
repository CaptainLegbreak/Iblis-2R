#include <intrin.h>
// Takes the owner's current state slot (activating it under the lock), refreshes its sub-messages and the three unit-based fields from the player unit, then
// resets the owner's pending state under the lock.
// non-original: memory-read phase completes the selected slot address before publishing active state.
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);

struct Element_140C8B020{char unknown[0x60];int state;char tail[0x4];};
struct Pool_140C8B020{Element_140C8B020* data;long long count;};
struct MessageVector_140C94680
{
    void Resize(unsigned long long nNewSize);   // 0x0000000140C94680
};
struct Ring_140C90B70{
    void sub_0000000140C90B70();   // 0x0000000140C90B70
void* unknown;Pool_140C8B020 slots;char gap[0x90-0x18];unsigned long long next;void* lock;bool active;Element_140C8B020* Current(){if(!slots.count)((MessageVector_140C94680*)(&slots))->Resize(1);return slots.data+next;}};
inline Element_140C8B020* Acquire_140C8B020(Ring_140C90B70* self){AcquireSRWLockExclusive(&self->lock);if(!self->slots.count)((MessageVector_140C94680*)(&self->slots))->Resize(1);decltype(self->Current()) slot;if(self->active)slot=self->slots.data+self->next;else{slot=self->Current();_ReadWriteBarrier();self->active=true;slot->state=1;}ReleaseSRWLockExclusive(&self->lock);return slot;}

struct Message_140718AE0;
struct Message_140721E60;
struct Message_14075D320;
struct Message_140C82530;
struct Message_1411DC480;
struct Owner_140718AE0;
struct Owner_140C82470;
struct SubMessage_14075D320;
struct SubMessage_140C82530;
struct sub_000000014073F6D0_Msg;
Message_140718AE0* sub_0000000140718AE0(Owner_140718AE0* pThis);   // 0x0000000140718AE0
Message_1411DC480* sub_0000000140C82470(Owner_140C82470* pThis);   // 0x0000000140C82470
SubMessage_140C82530* sub_0000000140C82530(Message_140C82530* pThis);   // 0x0000000140C82530
SubMessage_14075D320* sub_000000014075D320(Message_14075D320* pThis);   // 0x000000014075D320
sub_000000014073F6D0_Msg* sub_0000000140721E60(Message_140721E60* pThis);   // 0x0000000140721E60
struct Unit;
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
void sub_0000000140C96650(void* pState);   // 0x0000000140C96650
void sub_0000000140C97B20(void* pField, Unit* pUnit);   // 0x0000000140C97B20
void sub_0000000140C98950(void* pState, Unit* pUnit);   // 0x0000000140C98950
void sub_0000000140C96B70(void* pState, Unit* pUnit);   // 0x0000000140C96B70
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0
void sub_0000000140C97170(void* pState);   // 0x0000000140C97170

// 0x0000000140C8B020
void sub_0000000140C8B020(Ring_140C90B70* pOwner)
{
    Element_140C8B020* pSlot = Acquire_140C8B020(pOwner);
    sub_0000000140C95BF0(sub_0000000140718AE0((Owner_140718AE0*)pSlot));
    sub_0000000140C96650(sub_0000000140C82470((Owner_140C82470*)pSlot));
    Unit* pUnit = sub_0000000140073B10(g_PlayerIndex);
    sub_0000000140C97B20((char*)pSlot + 0x30, pUnit);
    pUnit = sub_0000000140073B10(g_PlayerIndex);
    void* pPart = sub_0000000140C82530((Message_140C82530*)pSlot);
    sub_0000000140C98950(pPart, pUnit);
    pUnit = sub_0000000140073B10(g_PlayerIndex);
    pPart = sub_000000014075D320((Message_14075D320*)pSlot);
    sub_0000000140C96B70(pPart, pUnit);
    sub_0000000140C97170(sub_0000000140721E60((Message_140721E60*)pSlot));
    AcquireSRWLockExclusive(&pOwner->lock);
    pOwner->sub_0000000140C90B70();
    pOwner->active = false;
    ReleaseSRWLockExclusive(&pOwner->lock);
}
