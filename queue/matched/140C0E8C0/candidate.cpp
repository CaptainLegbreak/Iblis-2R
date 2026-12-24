// Fills the current state message: refreshes its sub-messages and the three unit-based fields from the player
// unit, then resets the owner's pending state under its lock.
struct RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK* SRWLock);

struct Element140C0E440;
struct Message_1406A8DE0;
struct Message_1406B1F60;
struct Message_1406B2000;
struct Message_1406B20A0;
struct Message_1406B2160;
struct Owner_1400DCB50;
struct Owner_1406A8DE0;
struct Owner_1406B20A0;
struct SubMessage_1406B1F60;
struct SubMessage_1406B2000;
struct sub_00000001406CF9D0_Msg;
struct Unit;
struct sub_00000001406EF100_Object;
struct Message_1406BF410;
sub_00000001406EF100_Object* sub_00000001406BF410(Message_1406BF410* pThis);   // 0x00000001406BF410
void sub_0000000140C1CFE0(void* pState);   // 0x0000000140C1CFE0

Element140C0E440* sub_00000001400DCB50(Owner_1400DCB50* self);   // 0x00000001400DCB50
Message_1406A8DE0* sub_00000001406A8DE0(Owner_1406A8DE0* pThis);   // 0x00000001406A8DE0
Message_1406B20A0* sub_00000001406B20A0(Owner_1406B20A0* pOwner);   // 0x00000001406B20A0
SubMessage_1406B2000* sub_00000001406B2000(Message_1406B2000* pThis);   // 0x00000001406B2000
SubMessage_1406B1F60* sub_00000001406B1F60(Message_1406B1F60* pThis);   // 0x00000001406B1F60
sub_00000001406CF9D0_Msg* sub_00000001406B2160(Message_1406B2160* pThis);   // 0x00000001406B2160
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
void sub_0000000140C1A2C0(void* pState);   // 0x0000000140C1A2C0
void sub_0000000140C1AD20(void* pState);   // 0x0000000140C1AD20
void sub_0000000140C1C010(void* pField, Unit* pUnit);   // 0x0000000140C1C010
void sub_0000000140C1CE40(void* pState, Unit* pUnit);   // 0x0000000140C1CE40
void sub_0000000140C1B240(void* pState, Unit* pUnit);   // 0x0000000140C1B240
void sub_0000000140C1B860(void* pState);   // 0x0000000140C1B860
extern int g_PlayerIndex;   // 0x0000000141DD2314

struct Ring_140C14790
{
    void sub_0000000140C14790();   // 0x0000000140C14790
    char pad00[0xa0];
    RTL_SRWLOCK tLock;                      // 0xa0
    char bDirty;                            // 0xa8
};

// 0x0000000140C0E8C0
void sub_0000000140C0E8C0(Ring_140C14790* pOwner)
{
    void* pSlot = sub_00000001400DCB50((Owner_1400DCB50*)pOwner);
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
    sub_0000000140C1CFE0(sub_00000001406BF410((Message_1406BF410*)pSlot));
    AcquireSRWLockExclusive(&pOwner->tLock);
    pOwner->sub_0000000140C14790();
    pOwner->bDirty = 0;
    ReleaseSRWLockExclusive(&pOwner->tLock);
}
