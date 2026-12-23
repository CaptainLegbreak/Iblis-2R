// Fills the current state message: refreshes each of its sub-messages through its fill function and stamps the
// time field (ticks scaled by 2^-30), then resets the owner's pending state under its lock.
struct RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK* SRWLock);

struct Child_1407138E0;
struct Data_140713840;
struct Message_140713480;
struct Message_140713540;
struct Message_1407135F0;
struct Message_1407136B0;
struct Message_1407138E0;
struct Message_140C98FF0;
struct Message_140C99690;
struct Object_140713740;
struct Object_140713BB0;
struct Options_140C99730;
struct Options_140C99B20;
struct Owner_140069A60;
struct Owner_140713480;
struct Owner_140713540;
struct Owner_1407135F0;
struct Owner_140713740;
struct Owner_1407137D0;
struct Owner_140713840;
struct Owner_140713BB0;
struct Slot_140069A60;
struct Sub_1407136B0;
struct sub_000000014074A1C0_Msg;
struct Child_140713A20;
struct Message_140713A20
{
    Child_140713A20* MutableChild();   // 0x0000000140713A20
};
Slot_140069A60* sub_0000000140069A60(Owner_140069A60* pOwner);   // 0x0000000140069A60
Message_140713480* sub_0000000140713480(Owner_140713480* pThis);   // 0x0000000140713480
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0
Object_140713740* sub_0000000140713740(Owner_140713740* pOwner);   // 0x0000000140713740
void sub_0000000140C98FF0(Message_140C98FF0* pMessage);   // 0x0000000140C98FF0
sub_000000014074A1C0_Msg* sub_00000001407137D0(Owner_1407137D0* pOwner);   // 0x00000001407137D0
void sub_0000000140C99080(void* pState);   // 0x0000000140C99080
Data_140713840* sub_0000000140713840(Owner_140713840* pOwner);   // 0x0000000140713840
void sub_0000000140C99690(Message_140C99690* pMessage);   // 0x0000000140C99690
Child_1407138E0* sub_00000001407138E0(Message_1407138E0* pMessage);   // 0x00000001407138E0
void sub_0000000140C99730(Options_140C99730* pThis);   // 0x0000000140C99730
void sub_0000000140C997A0(void* pState);   // 0x0000000140C997A0
Object_140713BB0* sub_0000000140713BB0(Owner_140713BB0* pOwner);   // 0x0000000140713BB0
void sub_0000000140C99B20(Options_140C99B20* pThis);   // 0x0000000140C99B20
Message_140713540* sub_0000000140713540(Owner_140713540* pThis);   // 0x0000000140713540
void sub_0000000140C99C60(void* pState);   // 0x0000000140C99C60
Message_1407135F0* sub_00000001407135F0(Owner_1407135F0* pThis);   // 0x00000001407135F0
struct Message_140C99EB0;
void sub_0000000140C99EB0(Message_140C99EB0* pMessage);   // 0x0000000140C99EB0
Sub_1407136B0* sub_00000001407136B0(Message_1407136B0* pThis);   // 0x00000001407136B0
unsigned long long sub_0000000140BB8EE0();   // 0x0000000140BB8EE0
struct Stamp_140C8CC50
{
    char aPad00[0x10];
    unsigned int nHasBits;                  // 0x10
    char aPad14[4];
    float fTime;                            // 0x18
};
struct Ring_140C924F0
{
    void sub_0000000140C924F0();   // 0x0000000140C924F0
    char pad00[0xb8];
    RTL_SRWLOCK tLock;                      // 0xb8
    char bDirty;                            // 0xc0
};

// 0x0000000140C8CC50
void sub_0000000140C8CC50(Ring_140C924F0* pOwner)
{
    void* pSlot = sub_0000000140069A60((Owner_140069A60*)pOwner);
    sub_0000000140C95BF0(sub_0000000140713480((Owner_140713480*)pSlot));
    sub_0000000140C98FF0((Message_140C98FF0*)sub_0000000140713740((Owner_140713740*)pSlot));
    sub_0000000140C99080(sub_00000001407137D0((Owner_1407137D0*)pSlot));
    sub_0000000140C99690((Message_140C99690*)sub_0000000140713840((Owner_140713840*)pSlot));
    sub_0000000140C99730((Options_140C99730*)sub_00000001407138E0((Message_1407138E0*)pSlot));
    sub_0000000140C997A0(((Message_140713A20*)pSlot)->MutableChild());
    sub_0000000140C99B20((Options_140C99B20*)sub_0000000140713BB0((Owner_140713BB0*)pSlot));
    sub_0000000140C99C60(sub_0000000140713540((Owner_140713540*)pSlot));
    sub_0000000140C99EB0((Message_140C99EB0*)(sub_00000001407135F0((Owner_1407135F0*)pSlot)));
    Stamp_140C8CC50* pStamp = (Stamp_140C8CC50*)sub_00000001407136B0((Message_1407136B0*)pSlot);
    float fTime = (float)sub_0000000140BB8EE0() * (1.0f / 1073741824.0f);
    pStamp->nHasBits |= 1;
    pStamp->fTime = fTime;
    AcquireSRWLockExclusive(&pOwner->tLock);
    pOwner->sub_0000000140C924F0();
    pOwner->bDirty = 0;
    ReleaseSRWLockExclusive(&pOwner->tLock);
}
