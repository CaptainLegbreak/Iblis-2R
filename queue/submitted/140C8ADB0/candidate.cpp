// Fills the current state message: refreshes its sub-messages and the three unit-based fields from the player
// unit (id at g_141EBE5EC), then resets the owner's pending state under its lock.
struct RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK* SRWLock);

struct Owner_140085A90;
struct Element140C89D70;
struct Owner_140729470;
struct Message_140729470;
struct Message_140727AC0;
struct SubMessage_140727AC0;
struct Message_140727B60;
struct SubMessage_140727B60;
struct Owner_140727C00;
struct Message_1411DC480;
struct Message_140727CC0;
struct sub_000000014073F6D0_Object;
struct Unit;

Element140C89D70* sub_0000000140085A90(Owner_140085A90* self);   // 0x0000000140085A90
Message_140729470* sub_0000000140729470(Owner_140729470* pThis);   // 0x0000000140729470
SubMessage_140727AC0* sub_0000000140727AC0(Message_140727AC0* pThis);   // 0x0000000140727AC0
SubMessage_140727B60* sub_0000000140727B60(Message_140727B60* pThis);   // 0x0000000140727B60
Message_1411DC480* sub_0000000140727C00(Owner_140727C00* pThis);   // 0x0000000140727C00
sub_000000014073F6D0_Object* sub_0000000140727CC0(Message_140727CC0* pThis);   // 0x0000000140727CC0
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0
void sub_0000000140C96650(void* pState);   // 0x0000000140C96650
void sub_0000000140C97B20(void* pField, Unit* pUnit);   // 0x0000000140C97B20
void sub_0000000140C98950(void* pState, Unit* pUnit);   // 0x0000000140C98950
void sub_0000000140C96B70(void* pState, Unit* pUnit);   // 0x0000000140C96B70
void sub_0000000140C97170(void* pState);   // 0x0000000140C97170
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

struct Owner_140C8ADB0
{
    char pad00[0x98];
    RTL_SRWLOCK tLock;                      // 0x98
    char bDirty;                            // 0xA0
};
void sub_0000000140C90950(Owner_140C8ADB0* pOwner);   // 0x0000000140C90950

// 0x0000000140C8ADB0
void sub_0000000140C8ADB0(Owner_140C8ADB0* pOwner)
{
    void* pSlot = sub_0000000140085A90((Owner_140085A90*)pOwner);
    sub_0000000140C95BF0(sub_0000000140729470((Owner_140729470*)pSlot));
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
    AcquireSRWLockExclusive(&pOwner->tLock);
    sub_0000000140C90950(pOwner);
    pOwner->bDirty = 0;
    ReleaseSRWLockExclusive(&pOwner->tLock);
}
