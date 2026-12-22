struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string with a 64-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_14051EDB0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10 (top bit: the inline buffer)
    char aBuffer[0x40];                 // 0x18

    Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0
    ~Inner_14051EDB0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct OptionalByte_140575EA0
{
    unsigned char value;
    bool engaged;

    OptionalByte_140575EA0(OptionalByte_140575EA0&& other)
    {
        engaged = other.engaged;
        if (engaged)
            value = other.value;
    }
    ~OptionalByte_140575EA0() { engaged = false; }
};

struct Object_140561160;
Object_140561160* sub_0000000140561160(Object_140561160* self, Object_140561160* other);   // 0x0000000140561160
struct Object_140561100;
void sub_0000000140561100(Object_140561100* pThis);   // 0x0000000140561100

struct Element_140575EA0
{
    Inner_14051EDB0 tFirst;                 // 0x00
    Inner_14051EDB0 tSecond;                // 0x58
    unsigned char nKind;                    // 0xB0
    OptionalByte_140575EA0 tValue;          // 0xB1

    Element_140575EA0(Element_140575EA0&& other)
        : tFirst(static_cast<Inner_14051EDB0&&>(other.tFirst)), tSecond(static_cast<Inner_14051EDB0&&>(other.tSecond)),
          nKind(other.nKind), tValue(static_cast<OptionalByte_140575EA0&&>(other.tValue)) {}
};

struct Owner_140575EA0
{
    char unk0x00[0x38];
    Element_140575EA0* pBegin;              // 0x38
    Element_140575EA0* pEnd;                // 0x40
};

// Removes element nIndex by moving the last element into its place and popping the last one.
// 0x0000000140575EA0
void sub_0000000140575EA0(Owner_140575EA0* pOwner, unsigned long long nIndex)
{
    Element_140575EA0 tLast(static_cast<Element_140575EA0&&>(pOwner->pEnd[-1]));
    sub_0000000140561160((Object_140561160*)&pOwner->pBegin[nIndex], (Object_140561160*)&tLast);
    sub_0000000140561100((Object_140561100*)(pOwner->pEnd - 1));
    --pOwner->pEnd;
}
