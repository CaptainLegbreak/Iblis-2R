#include <intrin.h>
// Takes the owner's current state slot (activating it under the lock), refreshes its sub-messages and the three unit-based fields from the player unit, then
// resets the owner's pending state under the lock.
// non-original: memory-read phase completes the selected slot address before publishing active state.
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void*);

struct Element_140C0EB40{char unknown[0x60];int state;char tail[0x4];};
struct Pool_140C0EB40{Element_140C0EB40* data;long long count;};
struct MessageVector_140C189C0
{
    void Resize(unsigned long long nNewSize);   // 0x0000000140C189C0
};
struct Ring_140C149C0{
    void sub_0000000140C149C0();   // 0x0000000140C149C0
void* unknown;Pool_140C0EB40 slots;char gap[0x90-0x18];unsigned long long next;void* lock;bool active;Element_140C0EB40* Current(){if(!slots.count)((MessageVector_140C189C0*)(&slots))->Resize(1);return slots.data+next;}};
inline Element_140C0EB40* Acquire_140C0EB40(Ring_140C149C0* self){AcquireSRWLockExclusive(&self->lock);if(!self->slots.count)((MessageVector_140C189C0*)(&self->slots))->Resize(1);decltype(self->Current()) slot;if(self->active)slot=self->slots.data+self->next;else{slot=self->Current();_ReadWriteBarrier();self->active=true;slot->state=1;}ReleaseSRWLockExclusive(&self->lock);return slot;}

struct Message_1406A8DE0;
struct Message_1406B1F60;
struct Message_1406B2000;
struct Message_1406B20A0;
struct Message_1406B2160;
struct Owner_1406A8DE0;
struct Owner_1406B20A0;
struct SubMessage_1406B1F60;
struct SubMessage_1406B2000;
struct sub_00000001406CF9D0_Msg;
Message_1406A8DE0* sub_00000001406A8DE0(Owner_1406A8DE0* pThis);   // 0x00000001406A8DE0
Message_1406B20A0* sub_00000001406B20A0(Owner_1406B20A0* pThis);   // 0x00000001406B20A0
SubMessage_1406B2000* sub_00000001406B2000(Message_1406B2000* pThis);   // 0x00000001406B2000
SubMessage_1406B1F60* sub_00000001406B1F60(Message_1406B1F60* pThis);   // 0x00000001406B1F60
sub_00000001406CF9D0_Msg* sub_00000001406B2160(Message_1406B2160* pThis);   // 0x00000001406B2160
struct Unit;
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
void sub_0000000140C1AD20(void* pState);   // 0x0000000140C1AD20
void sub_0000000140C1C010(void* pField, Unit* pUnit);   // 0x0000000140C1C010
void sub_0000000140C1CE40(void* pState, Unit* pUnit);   // 0x0000000140C1CE40
void sub_0000000140C1B240(void* pState, Unit* pUnit);   // 0x0000000140C1B240
extern int g_PlayerIndex;   // 0x0000000141DD2314
void sub_0000000140C1A2C0(void* pState);   // 0x0000000140C1A2C0
void sub_0000000140C1B860(void* pState);   // 0x0000000140C1B860

// 0x0000000140C0EB40
void sub_0000000140C0EB40(Ring_140C149C0* pOwner)
{
    Element_140C0EB40* pSlot = Acquire_140C0EB40(pOwner);
    sub_0000000140C1A2C0(sub_00000001406A8DE0((Owner_1406A8DE0*)pSlot));
    sub_0000000140C1AD20(sub_00000001406B20A0((Owner_1406B20A0*)pSlot));
    Unit* pUnit = sub_000000014006B290(g_PlayerIndex);
    sub_0000000140C1C010((char*)pSlot + 0x28, pUnit);
    pUnit = sub_000000014006B290(g_PlayerIndex);
    void* pPart = sub_00000001406B2000((Message_1406B2000*)pSlot);
    sub_0000000140C1CE40(pPart, pUnit);
    pUnit = sub_000000014006B290(g_PlayerIndex);
    pPart = sub_00000001406B1F60((Message_1406B1F60*)pSlot);
    sub_0000000140C1B240(pPart, pUnit);
    sub_0000000140C1B860(sub_00000001406B2160((Message_1406B2160*)pSlot));
    AcquireSRWLockExclusive(&pOwner->lock);
    pOwner->sub_0000000140C149C0();
    pOwner->active = false;
    ReleaseSRWLockExclusive(&pOwner->lock);
}
