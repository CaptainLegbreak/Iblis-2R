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
struct Owner_140C86930
{
    void* pUnknown;
    SlotArray_140C86B60 tSlots;             // 0x08
    unsigned char aUnk18[0x700 - 0x18];
    unsigned long long nCurrent;            // 0x700
    unsigned long long nNext;               // 0x708
    RTL_SRWLOCK tLock;                      // 0x710
    bool bActive;                           // 0x718

    // Publishes the filled slot: advances the write index, and when the ring is full rotates the slots so the
    // oldest comes first and doubles the ring.
    void Commit()
    {
        unsigned long long nIndex = 0;
        if (tSlots.nCount != 1)
            nIndex = (nNext + 1) % tSlots.nCount;
        nNext = nIndex;
        if (nIndex == nCurrent || ((SlotView_140C86930*)tSlots.pSlots)[nIndex].nState != 0)
        {
            SlotView_140C86930* pSlots = (SlotView_140C86930*)tSlots.pSlots;
            sub_0000000140C94EC0((Slot_140C86B60*)pSlots, (Slot_140C86B60*)(pSlots + nCurrent), (Slot_140C86B60*)(pSlots + tSlots.nCount));
            unsigned long long nCount = tSlots.nCount;
            nCurrent = 0;
            nNext = nCount;
            unsigned long long nNew;
            if (nCount == 0)
                nNew = 1;
            else {
                nNew = nCount + nCount;
                if (nNew == 0)
                    nNew = 10;
            }
            sub_0000000140C92980(&tSlots, nNew);
        }
    }
};

// 0x0000000140C86930
void sub_0000000140C86930(Owner_140C86930* pOwner)
{
    void* pSlot = sub_0000000140C86BD0((Owner_140C86BD0*)pOwner);
    sub_0000000140C97170(sub_000000014072B3E0((Message_14072B3E0*)pSlot));
    sub_0000000140C997A0(((Message_140C82D80*)pSlot)->MutableChild());
    sub_0000000140C99C60(sub_000000014072B450((Owner_14072B450*)pSlot));
    sub_0000000140C99EB0(sub_000000014072B500((Owner_14072B500*)pSlot));
    Stamp_140C86930* pStamp = (Stamp_140C86930*)sub_000000014072B5C0((Message_14072B5C0*)pSlot);
    float fTime = (float)sub_0000000140BB8EE0() * (1.0f / 1073741824.0f);
    pStamp->nHasBits |= 1;
    pStamp->fTime = fTime;
    AcquireSRWLockExclusive(&pOwner->tLock);
    pOwner->Commit();
    pOwner->bActive = false;
    ReleaseSRWLockExclusive(&pOwner->tLock);
}
