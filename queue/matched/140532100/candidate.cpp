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
String_1400357E0* sub_0000000140172BD0(String_1400357E0* pTo, String_1400357E0* pFrom);   // 0x0000000140172BD0

struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct String_140532100
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10, top bit: the storage is not owned
    char aBuffer[0x30];                         // 0x18

    String_140532100(String_140532100&& other)
    {
        sub_0000000140172BD0((String_1400357E0*)this, (String_1400357E0*)&other);
    }
    ~String_140532100()
    {
        if (nCapacity >= 0)
        {
            void* pBuffer = pData;
            sub_0000000140B3AC60()->Free(pBuffer);
        }
    }
    String_140532100& operator=(String_140532100&& other)
    {
        reinterpret_cast<String_14007A040*>(this)->MoveFrom(reinterpret_cast<String_14007A040&>(other));
        return *this;
    }
};

#pragma pack(push, 4)
struct Element_140532100
{
    String_140532100 tName;                     // 0x00
    double dFirst;                              // 0x48
    unsigned int nC;                            // 0x50
    double dSecond;                             // 0x54
    unsigned int nF;                            // 0x5C

    Element_140532100(Element_140532100&& other) : tName(static_cast<String_140532100&&>(other.tName)), dFirst(other.dFirst), nC(other.nC), dSecond(other.dSecond), nF(other.nF) {}
    Element_140532100& operator=(Element_140532100&& other) = default;
};
#pragma pack(pop)

struct Owner_140532100
{
    char unk0x00[0x38];
    Element_140532100* pBegin;                  // 0x38
    Element_140532100* pEnd;                    // 0x40
};

// Removes element nIndex by moving the last element into its place and popping the last one.
// 0x0000000140532100
void sub_0000000140532100(Owner_140532100* pOwner, unsigned long long nIndex)
{
    Element_140532100 tLast(static_cast<Element_140532100&&>(pOwner->pEnd[-1]));
    pOwner->pBegin[nIndex] = static_cast<Element_140532100&&>(tLast);
    pOwner->pEnd[-1].~Element_140532100();
    --pOwner->pEnd;
}
