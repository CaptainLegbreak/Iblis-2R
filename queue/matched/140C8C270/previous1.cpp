// Fills the current state message: refreshes each of its sub-messages through its fill function and stamps the
// time field (ticks scaled by 2^-30), then resets the owner's pending state under its lock.
struct RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK* SRWLock);

struct Slot_140C86B60;
struct Message_14072B3E0;
struct Message_14072B450;
struct Message_14072B500;
struct Message_14072B5C0;
struct Owner_14072B450;
struct Owner_14072B500;
struct Owner_140C86BD0;
struct Sub_14072B5C0;
struct sub_000000014073F6D0_Object;
struct Child_140C82D80;
struct Message_140C82D80
{
    Child_140C82D80* MutableChild();   // 0x0000000140C82D80
};
Slot_140C86B60* sub_0000000140C86BD0(Owner_140C86BD0* pOwner);   // 0x0000000140C86BD0
sub_000000014073F6D0_Object* sub_000000014072B3E0(Message_14072B3E0* pThis);   // 0x000000014072B3E0
void sub_0000000140C97170(void* pState);   // 0x0000000140C97170
void sub_0000000140C997A0(void* pState);   // 0x0000000140C997A0
Message_14072B450* sub_000000014072B450(Owner_14072B450* pThis);   // 0x000000014072B450
void sub_0000000140C99C60(void* pState);   // 0x0000000140C99C60
Message_14072B500* sub_000000014072B500(Owner_14072B500* pThis);   // 0x000000014072B500
void sub_0000000140C99EB0(void* pState);   // 0x0000000140C99EB0
Sub_14072B5C0* sub_000000014072B5C0(Message_14072B5C0* pThis);   // 0x000000014072B5C0
unsigned long long sub_0000000140BB8EE0();   // 0x0000000140BB8EE0
struct Stamp_140C86930
{
    char aPad00[0x10];
    unsigned int nHasBits;                  // 0x10
    char aPad14[4];
    float fTime;                            // 0x18
};
struct Slot_140C86B60;
struct SlotArray_140C86B60
{
    Slot_140C86B60* pSlots;                 // 0x00
    unsigned long long nCount;              // 0x08
};
void sub_0000000140C92980(SlotArray_140C86B60* pSlots, unsigned long long nCount);   // 0x0000000140C92980
void sub_0000000140C94EC0(Slot_140C86B60* pFirst, Slot_140C86B60* pMiddle, Slot_140C86B60* pLast);   // 0x0000000140C94EC0
struct SlotView_140C86930
{
    unsigned char aUnknown00[0xA8];
    int nState;                             // 0xA8
    unsigned char aUnknownEnd[4];
};
struct Owner_140C8C270
{
    unsigned char aUnk0[0x78];
    RTL_SRWLOCK tLock;                      // 0x78
    bool bActive;                           // 0x80
};
void* sub_00000001400A3670(void* pEntry);   // 0x00000001400A3670
void sub_0000000140C91C70(Owner_140C8C270* pOwner);   // 0x0000000140C91C70

// 0x0000000140C8C270
void sub_0000000140C8C270(Owner_140C8C270* pOwner)
{
    void* pSlot = sub_00000001400A3670(pOwner);
    sub_0000000140C97170(sub_000000014072B3E0((Message_14072B3E0*)pSlot));
    sub_0000000140C99C60(sub_000000014072B450((Owner_14072B450*)pSlot));
    sub_0000000140C99EB0(sub_000000014072B500((Owner_14072B500*)pSlot));
    Stamp_140C86930* pStamp = (Stamp_140C86930*)sub_000000014072B5C0((Message_14072B5C0*)pSlot);
    float fTime = (float)sub_0000000140BB8EE0() * (1.0f / 1073741824.0f);
    pStamp->nHasBits |= 1;
    pStamp->fTime = fTime;
    AcquireSRWLockExclusive(&pOwner->tLock);
    sub_0000000140C91C70(pOwner);
    pOwner->bActive = false;
    ReleaseSRWLockExclusive(&pOwner->tLock);
}
