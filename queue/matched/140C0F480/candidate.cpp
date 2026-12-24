// Fills the current state message: refreshes its sub-messages and the three unit-based fields from the player
// unit (id at g_141DD2314), then resets the owner's pending state under its lock.
struct RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK* SRWLock);

struct Owner_140076D80;
struct Element140C0E440;
struct Owner_1406B9770;
struct Message_1406B9770;
struct Message_1406B7DC0;
struct SubMessage_1406B7DC0;
struct Message_1406B7E60;
struct SubMessage_1406B7E60;
struct Owner_1406B7F00;
struct Message_141157C40;
struct Message_1406B7FC0;
struct sub_00000001406CF9D0_Msg;
struct Unit;

Element140C0E440* sub_0000000140076D80(Owner_140076D80* self);   // 0x0000000140076D80
Message_1406B9770* sub_00000001406B9770(Owner_1406B9770* pThis);   // 0x00000001406B9770
SubMessage_1406B7DC0* sub_00000001406B7DC0(Message_1406B7DC0* pThis);   // 0x00000001406B7DC0
SubMessage_1406B7E60* sub_00000001406B7E60(Message_1406B7E60* pThis);   // 0x00000001406B7E60
Message_141157C40* sub_00000001406B7F00(Owner_1406B7F00* pThis);   // 0x00000001406B7F00
sub_00000001406CF9D0_Msg* sub_00000001406B7FC0(Message_1406B7FC0* pThis);   // 0x00000001406B7FC0
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
void sub_0000000140C1A2C0(void* pState);   // 0x0000000140C1A2C0
void sub_0000000140C1AD20(void* pState);   // 0x0000000140C1AD20
void sub_0000000140C1C010(void* pField, Unit* pUnit);   // 0x0000000140C1C010
void sub_0000000140C1CE40(void* pState, Unit* pUnit);   // 0x0000000140C1CE40
void sub_0000000140C1B240(void* pState, Unit* pUnit);   // 0x0000000140C1B240
void sub_0000000140C1B860(void* pState);   // 0x0000000140C1B860
extern int g_PlayerIndex;   // 0x0000000141DD2314

struct Ring_140C15020
{
    void sub_0000000140C15020();   // 0x0000000140C15020
    char pad00[0x98];
    RTL_SRWLOCK tLock;                      // 0x98
    char bDirty;                            // 0xA0
};

// 0x0000000140C0F480
void sub_0000000140C0F480(Ring_140C15020* pOwner)
{
    void* pSlot = sub_0000000140076D80((Owner_140076D80*)pOwner);
    sub_0000000140C1A2C0(sub_00000001406B9770((Owner_1406B9770*)pSlot));
    sub_0000000140C1AD20(sub_00000001406B7F00((Owner_1406B7F00*)pSlot));
    Unit* pUnit = sub_000000014006B290(g_PlayerIndex);
    sub_0000000140C1C010((char*)pSlot + 0x20, pUnit);
    pUnit = sub_000000014006B290(g_PlayerIndex);
    void* pPart = sub_00000001406B7E60((Message_1406B7E60*)pSlot);
    sub_0000000140C1CE40(pPart, pUnit);
    pUnit = sub_000000014006B290(g_PlayerIndex);
    pPart = sub_00000001406B7DC0((Message_1406B7DC0*)pSlot);
    sub_0000000140C1B240(pPart, pUnit);
    sub_0000000140C1B860(sub_00000001406B7FC0((Message_1406B7FC0*)pSlot));
    AcquireSRWLockExclusive(&pOwner->tLock);
    pOwner->sub_0000000140C15020();
    pOwner->bDirty = 0;
    ReleaseSRWLockExclusive(&pOwner->tLock);
}
