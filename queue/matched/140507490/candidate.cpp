struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a 64-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_1404B0A80
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10 (top bit: the inline buffer)
    char aBuffer[0x40];                 // 0x18

    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
    ~Inner_1404B0A80()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct OptionalByte_140507490
{
    unsigned char value;
    bool engaged;

    OptionalByte_140507490(OptionalByte_140507490&& other)
    {
        engaged = other.engaged;
        if (engaged)
            value = other.value;
    }
    ~OptionalByte_140507490() { engaged = false; }
};

struct Object_1404F26E0;
Object_1404F26E0* sub_00000001404F26E0(Object_1404F26E0* self, Object_1404F26E0* other);   // 0x00000001404F26E0
struct Object_1404F2680;
void sub_00000001404F2680(Object_1404F2680* pThis);   // 0x00000001404F2680

struct Element_140507490
{
    Inner_1404B0A80 tFirst;                 // 0x00
    Inner_1404B0A80 tSecond;                // 0x58
    unsigned char nKind;                    // 0xB0
    OptionalByte_140507490 tValue;          // 0xB1

    Element_140507490(Element_140507490&& other)
        : tFirst(static_cast<Inner_1404B0A80&&>(other.tFirst)), tSecond(static_cast<Inner_1404B0A80&&>(other.tSecond)),
          nKind(other.nKind), tValue(static_cast<OptionalByte_140507490&&>(other.tValue)) {}
};

struct Owner_140507490
{
    char unk0x00[0x38];
    Element_140507490* pBegin;              // 0x38
    Element_140507490* pEnd;                // 0x40
};

// Removes element nIndex by moving the last element into its place and popping the last one.
// 0x0000000140507490
void sub_0000000140507490(Owner_140507490* pOwner, unsigned long long nIndex)
{
    Element_140507490 tLast(static_cast<Element_140507490&&>(pOwner->pEnd[-1]));
    sub_00000001404F26E0((Object_1404F26E0*)&pOwner->pBegin[nIndex], (Object_1404F26E0*)&tLast);
    sub_00000001404F2680((Object_1404F2680*)(pOwner->pEnd - 1));
    --pOwner->pEnd;
}
