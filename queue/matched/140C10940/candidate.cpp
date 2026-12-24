// Fills the current state message: refreshes each of its sub-messages through its fill function and stamps the
// time field (ticks scaled by 2^-30), then resets the owner's pending state under its lock.
struct RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK* SRWLock);

struct Element_140C19590;
struct Message_1406BB6E0;
struct Message_1406BB750;
struct Message_1406BB800;
struct Message_1406BB8C0;
struct Owner_1406BB750;
struct Owner_1406BB800;
struct Owner_140C0B2A0;
struct Sub_1406BB8C0;
struct sub_00000001406CF9D0_Msg;
struct Child_140C07450;
struct Message_140C07450
{
    Child_140C07450* MutableChild();   // 0x0000000140C07450
};
Element_140C19590* sub_0000000140C0B2A0(Owner_140C0B2A0* pOwner);   // 0x0000000140C0B2A0
sub_00000001406CF9D0_Msg* sub_00000001406BB6E0(Message_1406BB6E0* pThis);   // 0x00000001406BB6E0
void sub_0000000140C1B860(void* pState);   // 0x0000000140C1B860
void sub_0000000140C1DCA0(void* pState);   // 0x0000000140C1DCA0
Message_1406BB750* sub_00000001406BB750(Owner_1406BB750* pThis);   // 0x00000001406BB750
void sub_0000000140C1E160(void* pState);   // 0x0000000140C1E160
Message_1406BB800* sub_00000001406BB800(Owner_1406BB800* pThis);   // 0x00000001406BB800
struct Message_140C1E3B0;
void sub_0000000140C1E3B0(Message_140C1E3B0* pMessage);   // 0x0000000140C1E3B0
Sub_1406BB8C0* sub_00000001406BB8C0(Message_1406BB8C0* pThis);   // 0x00000001406BB8C0
unsigned long long sub_0000000140B3ED50();   // 0x0000000140B3ED50
struct Stamp_140C0B000
{
    char aPad00[0x10];
    unsigned int nHasBits;                  // 0x10
    char aPad14[4];
    float fTime;                            // 0x18
};
struct Element_140C19590;
struct SlotArray_140C0B230
{
    Element_140C19590* pSlots;                 // 0x00
    unsigned long long nCount;              // 0x08
};
void sub_0000000140C17050(SlotArray_140C0B230* pSlots, unsigned long long nCount);   // 0x0000000140C17050
Element_140C19590* sub_0000000140C19590(Element_140C19590* pFirst, Element_140C19590* pMiddle, Element_140C19590* pLast);   // 0x0000000140C19590
struct SlotView_140C0B000
{
    unsigned char aUnknown00[0xA8];
    int nState;                             // 0xA8
    unsigned char aUnknownEnd[4];
};
struct Ring_140C16340
{
    void sub_0000000140C16340();   // 0x0000000140C16340
    unsigned char aUnk0[0x78];
    RTL_SRWLOCK tLock;                      // 0x78
    bool bActive;                           // 0x80
};
struct Entry;
struct Owner;
Entry* sub_0000000140092D70(Owner*self);   // 0x0000000140092D70

// 0x0000000140C10940
void sub_0000000140C10940(Ring_140C16340* pOwner)
{
    void* pSlot = ((void*)sub_0000000140092D70((Owner*)pOwner));
    sub_0000000140C1B860(sub_00000001406BB6E0((Message_1406BB6E0*)pSlot));
    sub_0000000140C1E160(sub_00000001406BB750((Owner_1406BB750*)pSlot));
    sub_0000000140C1E3B0((Message_140C1E3B0*)(sub_00000001406BB800((Owner_1406BB800*)pSlot)));
    Stamp_140C0B000* pStamp = (Stamp_140C0B000*)sub_00000001406BB8C0((Message_1406BB8C0*)pSlot);
    float fTime = (float)sub_0000000140B3ED50() * (1.0f / 1073741824.0f);
    pStamp->nHasBits |= 1;
    pStamp->fTime = fTime;
    AcquireSRWLockExclusive(&pOwner->tLock);
    pOwner->sub_0000000140C16340();
    pOwner->bActive = false;
    ReleaseSRWLockExclusive(&pOwner->tLock);
}
