struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
struct String_000000014005D060
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_000000014005D060(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0(reinterpret_cast<String_140035890*>(this), pText, nLength);
    }
    String_000000014005D060(String_000000014005D060&& other);   // 0x000000014005D060
    ~String_000000014005D060()
    {
        if (!bNotOwned)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
String_000000014005D060 sub_0000000140BC5040(int nValue);   // 0x0000000140BC5040
// iblis: differs other units use the hidden-return form void(String*,int); declared by value here so the result is a temporary passed on from the return pointer, which the original does

struct ProtoString_1413B9650;
struct Message_140064CD0;
struct Message_140064D90;
struct Message_140064E40;
struct Message_140064EF0;
struct Owner_140064EF0;
struct Owner_1400698E0;
struct Slot_1400698E0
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
Manager_C84210* sub_0000000140C84210();   // 0x0000000140C84210
Slot_1400698E0* sub_00000001400698E0(Owner_1400698E0* pOwner);   // 0x00000001400698E0
Message_140064EF0* sub_0000000140064EF0(Owner_140064EF0* pThis);   // 0x0000000140064EF0
void sub_0000000140064CD0(Message_140064CD0* pThis, const char* pValue);   // 0x0000000140064CD0
void sub_0000000140064D90(Message_140064D90* pThis, const ProtoString_1413B9650* pValue);   // 0x0000000140064D90
void sub_0000000140064E40(Message_140064E40* pThis, const ProtoString_1413B9650* pValue);   // 0x0000000140064E40
void sub_0000000140C95A90(unsigned long long nIndex);   // 0x0000000140C95A90

inline const ProtoString_1413B9650* AsProto(const String_000000014005D060& tString)
{
    return reinterpret_cast<const ProtoString_1413B9650*>(&tString);
}

// Fills the next slot's message with a name and two numbers written as text, marks the slot ready and signals event 4.
// 0x000000014006C7C0
void sub_000000014006C7C0(void* pUnused, const char* const* ppName, const int* pFirst, const int* pSecond)
{
    int nSecond = *pSecond;
    int nFirst = *pFirst;
    const char* pName = *ppName;
    Slot_1400698E0* pSlot = sub_00000001400698E0(reinterpret_cast<Owner_1400698E0*>(&sub_0000000140C84210()->tSlots));
    Message_140064EF0* pMessage = sub_0000000140064EF0(reinterpret_cast<Owner_140064EF0*>(pSlot));
    sub_0000000140064CD0(reinterpret_cast<Message_140064CD0*>(pMessage), pName);
    sub_0000000140064D90(reinterpret_cast<Message_140064D90*>(pMessage), AsProto(sub_0000000140BC5040(nFirst)));
    sub_0000000140064E40(reinterpret_cast<Message_140064E40*>(pMessage), AsProto(sub_0000000140BC5040(nSecond)));
    pSlot->nState = 2;
    sub_0000000140C95A90(4);
}
