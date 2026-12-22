struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct String_14005CEC0;

struct String_1402A5050
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10, top bit: the storage is not owned
    char aBuffer[0x9B];                         // 0x18

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
    ~String_1402A5050()
    {
        if (nCapacity >= 0)
        {
            void* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
    String_1402A5050& operator=(String_1402A5050&& other)
    {
        reinterpret_cast<String_140088E90*>(this)->MoveFrom(reinterpret_cast<String_140088E90&>(other));
        return *this;
    }
};

struct Element_140835200
{
    String_1402A5050 tName;                     // 0x00
    float fValue;                               // 0xB8
    unsigned char nFlag;                        // 0xBC

    Element_140835200(Element_140835200&& other) : tName(static_cast<String_1402A5050&&>(other.tName)), fValue(other.fValue), nFlag(other.nFlag) {}
    Element_140835200& operator=(Element_140835200&& other)
    {
        tName = static_cast<String_1402A5050&&>(other.tName);
        fValue = other.fValue;
        nFlag = other.nFlag;
        return *this;
    }
};

struct Owner_140835200
{
    char unk0x00[0x38];
    Element_140835200* pBegin;                  // 0x38
    Element_140835200* pEnd;                    // 0x40
};

// Removes element nIndex by moving the last element into its place and popping the last one.
// 0x0000000140835200
void sub_0000000140835200(Owner_140835200* pOwner, unsigned long long nIndex)
{
    Element_140835200 tLast(static_cast<Element_140835200&&>(pOwner->pEnd[-1]));
    pOwner->pBegin[nIndex] = static_cast<Element_140835200&&>(tLast);
    pOwner->pEnd[-1].~Element_140835200();
    --pOwner->pEnd;
}
