struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
struct String_000000014005D040
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_000000014005D040(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), pText, nLength);
    }
    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
    ~String_000000014005D040()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
String_000000014005D040 sub_0000000140B4AD00(int nValue);   // 0x0000000140B4AD00
// iblis: differs other units use the hidden-return form void(String*,int); declared by value here so the result is a temporary passed on from the return pointer, which the original does

struct ProtoString_14132B2C0;
struct Message_14005FDD0;
struct Message_14005FE90;
struct Message_14005FF40;
struct Message_14005FFF0;
struct Owner_14005FFF0;
struct Owner_140064390;
struct Slot_140064390
{
    unsigned char aUnknown00[0x28];
    int nState;                              // +0x28
    unsigned char aUnknownEnd[0x30 - 0x28 - 4];
};
struct Manager_C84210
{
    unsigned char aUnknown000[0x488];
    unsigned char tSlots;                    // +0x488, the slot owner
};
Manager_C84210* sub_0000000140C088E0();   // 0x0000000140C088E0
Slot_140064390* sub_0000000140064390(Owner_140064390* pOwner);   // 0x0000000140064390
Message_14005FFF0* sub_000000014005FFF0(Owner_14005FFF0* pThis);   // 0x000000014005FFF0
void sub_000000014005FDD0(Message_14005FDD0* pThis, const char* pValue);   // 0x000000014005FDD0
void sub_000000014005FE90(Message_14005FE90* pThis, const ProtoString_14132B2C0* pValue);   // 0x000000014005FE90
void sub_000000014005FF40(Message_14005FF40* pThis, const ProtoString_14132B2C0* pValue);   // 0x000000014005FF40
void sub_0000000140C1A160(unsigned long long nIndex);   // 0x0000000140C1A160

inline const ProtoString_14132B2C0* AsProto(const String_000000014005D040& tString)
{
    return reinterpret_cast<const ProtoString_14132B2C0*>(&tString);
}

// Fills the next slot's message with a name and two numbers written as text, marks the slot ready and signals event 4.
// 0x0000000140066DD0
void sub_0000000140066DD0(void* pUnused, const char* const* ppName, const int* pFirst, const int* pSecond)
{
    int nSecond = *pSecond;
    int nFirst = *pFirst;
    const char* pName = *ppName;
    Slot_140064390* pSlot = sub_0000000140064390(reinterpret_cast<Owner_140064390*>(&sub_0000000140C088E0()->tSlots));
    Message_14005FFF0* pMessage = sub_000000014005FFF0(reinterpret_cast<Owner_14005FFF0*>(pSlot));
    sub_000000014005FDD0(reinterpret_cast<Message_14005FDD0*>(pMessage), pName);
    sub_000000014005FE90(reinterpret_cast<Message_14005FE90*>(pMessage), AsProto(sub_0000000140B4AD00(nFirst)));
    sub_000000014005FF40(reinterpret_cast<Message_14005FF40*>(pMessage), AsProto(sub_0000000140B4AD00(nSecond)));
    pSlot->nState = 2;
    sub_0000000140C1A160(4);
}
