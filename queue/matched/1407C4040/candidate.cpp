struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct String_14005CEA0;

struct String_14025D300
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10, top bit: the storage is not owned
    char aBuffer[0x9B];                         // 0x18

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
    ~String_14025D300()
    {
        if (nCapacity >= 0)
        {
            void* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
    String_14025D300& operator=(String_14025D300&& other)
    {
        reinterpret_cast<String_14007A040*>(this)->MoveFrom(reinterpret_cast<String_14007A040&>(other));
        return *this;
    }
};

struct Element_1407C4040
{
    String_14025D300 tName;                     // 0x00
    float fValue;                               // 0xB8
    unsigned char nFlag;                        // 0xBC

    Element_1407C4040(Element_1407C4040&& other) : tName(static_cast<String_14025D300&&>(other.tName)), fValue(other.fValue), nFlag(other.nFlag) {}
    Element_1407C4040& operator=(Element_1407C4040&& other)
    {
        tName = static_cast<String_14025D300&&>(other.tName);
        fValue = other.fValue;
        nFlag = other.nFlag;
        return *this;
    }
};

struct Owner_1407C4040
{
    char unk0x00[0x38];
    Element_1407C4040* pBegin;                  // 0x38
    Element_1407C4040* pEnd;                    // 0x40
};

// Removes element nIndex by moving the last element into its place and popping the last one.
// 0x00000001407C4040
void sub_00000001407C4040(Owner_1407C4040* pOwner, unsigned long long nIndex)
{
    Element_1407C4040 tLast(static_cast<Element_1407C4040&&>(pOwner->pEnd[-1]));
    pOwner->pBegin[nIndex] = static_cast<Element_1407C4040&&>(tLast);
    pOwner->pEnd[-1].~Element_1407C4040();
    --pOwner->pEnd;
}
