// Fills the current state message: refreshes its sub-messages and the three unit-based fields from the player
// unit, then resets the owner's pending state under its lock.
struct RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK* SRWLock);

struct Element140C89D70;
struct Message_140718AE0;
struct Message_140721C60;
struct Message_140721D00;
struct Message_140721DA0;
struct Message_140721E60;
struct Owner_140085920;
struct Owner_140718AE0;
struct Owner_140721DA0;
struct SubMessage_140721C60;
struct SubMessage_140721D00;
struct sub_000000014073F6D0_Object;
struct Unit;

Element140C89D70* sub_0000000140085920(Owner_140085920* self);   // 0x0000000140085920
Message_140718AE0* sub_0000000140718AE0(Owner_140718AE0* pThis);   // 0x0000000140718AE0
Message_140721DA0* sub_0000000140721DA0(Owner_140721DA0* pOwner);   // 0x0000000140721DA0
SubMessage_140721D00* sub_0000000140721D00(Message_140721D00* pThis);   // 0x0000000140721D00
SubMessage_140721C60* sub_0000000140721C60(Message_140721C60* pThis);   // 0x0000000140721C60
sub_000000014073F6D0_Object* sub_0000000140721E60(Message_140721E60* pThis);   // 0x0000000140721E60
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0
void sub_0000000140C96650(void* pState);   // 0x0000000140C96650
void sub_0000000140C97B20(void* pField, Unit* pUnit);   // 0x0000000140C97B20
void sub_0000000140C98950(void* pState, Unit* pUnit);   // 0x0000000140C98950
void sub_0000000140C96B70(void* pState, Unit* pUnit);   // 0x0000000140C96B70
void sub_0000000140C97170(void* pState);   // 0x0000000140C97170
extern int g_PlayerIndex;   // 0x0000000141EBE5EC

struct Owner_140C89BD0
{
    char pad00[0x98];
    RTL_SRWLOCK tLock;                      // 0x98
    char bDirty;                            // 0xa0
};
void sub_0000000140C8FC80(Owner_140C89BD0* pOwner);   // 0x0000000140C8FC80

// 0x0000000140C89BD0
void sub_0000000140C89BD0(Owner_140C89BD0* pOwner)
{
    void* pSlot = sub_0000000140085920((Owner_140085920*)pOwner);
    sub_0000000140C95BF0(sub_0000000140718AE0((Owner_140718AE0*)pSlot));
    sub_0000000140C96650(sub_0000000140721DA0((Owner_140721DA0*)pSlot));
    Unit* pUnit = sub_0000000140073B10(g_PlayerIndex);
    sub_0000000140C97B20((char*)pSlot + 0x28, pUnit);
    pUnit = sub_0000000140073B10(g_PlayerIndex);
    void* pPart = sub_0000000140721D00((Message_140721D00*)pSlot);
    sub_0000000140C98950(pPart, pUnit);
    pUnit = sub_0000000140073B10(g_PlayerIndex);
    pPart = sub_0000000140721C60((Message_140721C60*)pSlot);
    sub_0000000140C96B70(pPart, pUnit);
    sub_0000000140C97170(sub_0000000140721E60((Message_140721E60*)pSlot));
    AcquireSRWLockExclusive(&pOwner->tLock);
    sub_0000000140C8FC80(pOwner);
    pOwner->bDirty = 0;
    ReleaseSRWLockExclusive(&pOwner->tLock);
}
