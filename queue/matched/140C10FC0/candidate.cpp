// Fills the current state message: refreshes each of its sub-messages through its fill function and stamps the
// time field (ticks scaled by 2^-30), then resets the owner's pending state under its lock.
struct RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK* SRWLock);

struct Child_1406A3BE0;
struct Data_1406A3B40;
struct Message_1406A3780;
struct Message_1406A3840;
struct Message_1406A38F0;
struct Message_1406A39B0;
struct Message_1406A3BE0;
struct Message_140C1D4F0;
struct Message_140C1DB90;
struct Object_1406A3A40;
struct Object_1406A3EB0;
struct Options_140C1DC30;
struct Options_140C1E020;
struct Owner_140064450;
struct Owner_1406A3780;
struct Owner_1406A3840;
struct Owner_1406A38F0;
struct Owner_1406A3A40;
struct Owner_1406A3AD0;
struct Owner_1406A3B40;
struct Owner_1406A3EB0;
struct Slot_140064450;
struct Sub_1406A39B0;
struct sub_00000001406DA4C0_Msg;
struct Child_1406A3D20;
struct Message_1406A3D20
{
    Child_1406A3D20* MutableChild();   // 0x00000001406A3D20
};
Slot_140064450* sub_0000000140064450(Owner_140064450* pOwner);   // 0x0000000140064450
Message_1406A3780* sub_00000001406A3780(Owner_1406A3780* pThis);   // 0x00000001406A3780
void sub_0000000140C1A2C0(void* pState);   // 0x0000000140C1A2C0
Object_1406A3A40* sub_00000001406A3A40(Owner_1406A3A40* pOwner);   // 0x00000001406A3A40
void sub_0000000140C1D4F0(Message_140C1D4F0* pMessage);   // 0x0000000140C1D4F0
sub_00000001406DA4C0_Msg* sub_00000001406A3AD0(Owner_1406A3AD0* pOwner);   // 0x00000001406A3AD0
void sub_0000000140C1D580(void* pState);   // 0x0000000140C1D580
Data_1406A3B40* sub_00000001406A3B40(Owner_1406A3B40* pOwner);   // 0x00000001406A3B40
void sub_0000000140C1DB90(Message_140C1DB90* pMessage);   // 0x0000000140C1DB90
Child_1406A3BE0* sub_00000001406A3BE0(Message_1406A3BE0* pMessage);   // 0x00000001406A3BE0
void sub_0000000140C1DC30(Options_140C1DC30* pThis);   // 0x0000000140C1DC30
void sub_0000000140C1DCA0(void* pState);   // 0x0000000140C1DCA0
Object_1406A3EB0* sub_00000001406A3EB0(Owner_1406A3EB0* pOwner);   // 0x00000001406A3EB0
void sub_0000000140C1E020(Options_140C1E020* pThis);   // 0x0000000140C1E020
Message_1406A3840* sub_00000001406A3840(Owner_1406A3840* pThis);   // 0x00000001406A3840
void sub_0000000140C1E160(void* pState);   // 0x0000000140C1E160
Message_1406A38F0* sub_00000001406A38F0(Owner_1406A38F0* pThis);   // 0x00000001406A38F0
struct Message_140C1E3B0;
void sub_0000000140C1E3B0(Message_140C1E3B0* pMessage);   // 0x0000000140C1E3B0
Sub_1406A39B0* sub_00000001406A39B0(Message_1406A39B0* pThis);   // 0x00000001406A39B0
unsigned long long sub_0000000140B3ED50();   // 0x0000000140B3ED50
struct Stamp_140C10FC0
{
    char aPad00[0x10];
    unsigned int nHasBits;                  // 0x10
    char aPad14[4];
    float fTime;                            // 0x18
};
struct Ring_140C16970
{
    void sub_0000000140C16970();   // 0x0000000140C16970
    char pad00[0xc0];
    RTL_SRWLOCK tLock;                      // 0xc0
    char bDirty;                            // 0xc8
};

// 0x0000000140C10FC0
void sub_0000000140C10FC0(Ring_140C16970* pOwner)
{
    void* pSlot = sub_0000000140064450((Owner_140064450*)pOwner);
    sub_0000000140C1A2C0(sub_00000001406A3780((Owner_1406A3780*)pSlot));
    sub_0000000140C1D4F0((Message_140C1D4F0*)sub_00000001406A3A40((Owner_1406A3A40*)pSlot));
    sub_0000000140C1D580(sub_00000001406A3AD0((Owner_1406A3AD0*)pSlot));
    sub_0000000140C1DB90((Message_140C1DB90*)sub_00000001406A3B40((Owner_1406A3B40*)pSlot));
    sub_0000000140C1DC30((Options_140C1DC30*)sub_00000001406A3BE0((Message_1406A3BE0*)pSlot));
    sub_0000000140C1DCA0(((Message_1406A3D20*)pSlot)->MutableChild());
    sub_0000000140C1E020((Options_140C1E020*)sub_00000001406A3EB0((Owner_1406A3EB0*)pSlot));
    sub_0000000140C1E160(sub_00000001406A3840((Owner_1406A3840*)pSlot));
    sub_0000000140C1E3B0((Message_140C1E3B0*)(sub_00000001406A38F0((Owner_1406A38F0*)pSlot)));
    Stamp_140C10FC0* pStamp = (Stamp_140C10FC0*)sub_00000001406A39B0((Message_1406A39B0*)pSlot);
    float fTime = (float)sub_0000000140B3ED50() * (1.0f / 1073741824.0f);
    pStamp->nHasBits |= 1;
    pStamp->fTime = fTime;
    AcquireSRWLockExclusive(&pOwner->tLock);
    pOwner->sub_0000000140C16970();
    pOwner->bDirty = 0;
    ReleaseSRWLockExclusive(&pOwner->tLock);
}
