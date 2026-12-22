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
String_140035890* sub_00000001401B0520(String_140035890* pTo, String_140035890* pFrom);   // 0x00000001401B0520

struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct String_1405A0A30
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    long long nCapacity;                        // 0x10, top bit: the storage is not owned
    char aBuffer[0x30];                         // 0x18

    String_1405A0A30(String_1405A0A30&& other)
    {
        sub_00000001401B0520((String_140035890*)this, (String_140035890*)&other);
    }
    ~String_1405A0A30()
    {
        if (nCapacity >= 0)
        {
            void* pBuffer = pData;
            sub_0000000140BB4BD0()->Free(pBuffer);
        }
    }
    String_1405A0A30& operator=(String_1405A0A30&& other)
    {
        reinterpret_cast<String_140088E90*>(this)->MoveFrom(reinterpret_cast<String_140088E90&>(other));
        return *this;
    }
};

#pragma pack(push, 4)
struct Element_1405A0A30
{
    String_1405A0A30 tName;                     // 0x00
    double dFirst;                              // 0x48
    unsigned int nC;                            // 0x50
    double dSecond;                             // 0x54
    unsigned int nF;                            // 0x5C

    Element_1405A0A30(Element_1405A0A30&& other) : tName(static_cast<String_1405A0A30&&>(other.tName)), dFirst(other.dFirst), nC(other.nC), dSecond(other.dSecond), nF(other.nF) {}
    Element_1405A0A30& operator=(Element_1405A0A30&& other) = default;
};
#pragma pack(pop)

struct Owner_1405A0A30
{
    char unk0x00[0x38];
    Element_1405A0A30* pBegin;                  // 0x38
    Element_1405A0A30* pEnd;                    // 0x40
};

// Removes element nIndex by moving the last element into its place and popping the last one.
// 0x00000001405A0A30
void sub_00000001405A0A30(Owner_1405A0A30* pOwner, unsigned long long nIndex)
{
    Element_1405A0A30 tLast(static_cast<Element_1405A0A30&&>(pOwner->pEnd[-1]));
    pOwner->pBegin[nIndex] = static_cast<Element_1405A0A30&&>(tLast);
    pOwner->pEnd[-1].~Element_1405A0A30();
    --pOwner->pEnd;
}
