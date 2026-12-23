#include <intrin.h>
// Takes the owner's current state slot (activating it under the lock), refreshes its sub-messages and the three unit-based fields from the player unit, then
// resets the owner's pending state under the lock.
// non-original: memory-read phase completes the selected slot address before publishing active state.
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);

struct Element_140C8A810{char unknown[0x58];int state;char tail[0x4];};
struct Pool140C8AA40{Element_140C8A810* data;long long count;};
void sub_0000000140C94550(Pool140C8AA40* pArray, long long nCapacity);   // 0x0000000140C94550
struct Owner_140C8A810{void* unknown;Pool140C8AA40 slots;char gap[0x88-0x18];unsigned long long next;void* lock;bool active;Element_140C8A810* Current(){if(!slots.count)sub_0000000140C94550(&slots,1);return slots.data+next;}};
inline Element_140C8A810* Acquire_140C8A810(Owner_140C8A810* self){AcquireSRWLockExclusive(&self->lock);if(!self->slots.count)sub_0000000140C94550(&self->slots,1);decltype(self->Current()) slot;if(self->active)slot=self->slots.data+self->next;else{slot=self->Current();_ReadWriteBarrier();self->active=true;slot->state=1;}ReleaseSRWLockExclusive(&self->lock);return slot;}

struct Message_140718AE0;
struct Message_140727AC0;
struct Message_140727B60;
struct Message_140727CC0;
struct Message_1411DC480;
struct Owner_140718AE0;
struct Owner_140727C00;
struct SubMessage_140727AC0;
struct SubMessage_140727B60;
struct sub_000000014073F6D0_Object;
Message_140718AE0* sub_0000000140718AE0(Owner_140718AE0* pThis);   // 0x0000000140718AE0
Message_1411DC480* sub_0000000140727C00(Owner_140727C00* pThis);   // 0x0000000140727C00
SubMessage_140727B60* sub_0000000140727B60(Message_140727B60* pThis);   // 0x0000000140727B60
SubMessage_140727AC0* sub_0000000140727AC0(Message_140727AC0* pThis);   // 0x0000000140727AC0
sub_000000014073F6D0_Object* sub_0000000140727CC0(Message_140727CC0* pThis);   // 0x0000000140727CC0
struct Unit;
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
void sub_0000000140C96650(void* pState);   // 0x0000000140C96650
void sub_0000000140C97B20(void* pField, Unit* pUnit);   // 0x0000000140C97B20
void sub_0000000140C98950(void* pState, Unit* pUnit);   // 0x0000000140C98950
void sub_0000000140C96B70(void* pState, Unit* pUnit);   // 0x0000000140C96B70
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0
void sub_0000000140C97170(void* pState);   // 0x0000000140C97170
void sub_0000000140C90510(Owner_140C8A810* pOwner);   // 0x0000000140C90510

// 0x0000000140C8A810
void sub_0000000140C8A810(Owner_140C8A810* pOwner)
{
    Element_140C8A810* pSlot = Acquire_140C8A810(pOwner);
    sub_0000000140C95BF0(sub_0000000140718AE0((Owner_140718AE0*)pSlot));
    sub_0000000140C96650(sub_0000000140727C00((Owner_140727C00*)pSlot));
    Unit* pUnit = sub_0000000140073B10(g_PlayerIndex);
    sub_0000000140C97B20((char*)pSlot + 0x20, pUnit);
    pUnit = sub_0000000140073B10(g_PlayerIndex);
    void* pPart = sub_0000000140727B60((Message_140727B60*)pSlot);
    sub_0000000140C98950(pPart, pUnit);
    pUnit = sub_0000000140073B10(g_PlayerIndex);
    pPart = sub_0000000140727AC0((Message_140727AC0*)pSlot);
    sub_0000000140C96B70(pPart, pUnit);
    sub_0000000140C97170(sub_0000000140727CC0((Message_140727CC0*)pSlot));
    AcquireSRWLockExclusive(&pOwner->lock);
    sub_0000000140C90510(pOwner);
    pOwner->active = false;
    ReleaseSRWLockExclusive(&pOwner->lock);
}
