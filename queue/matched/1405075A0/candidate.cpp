struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x40];                 // 0x18

    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
    ~Inner_1404B0A80()
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

// An optional byte: its value and whether it is set.
struct OptionalByte_1405075A0
{
    unsigned char value;
    bool engaged;

    OptionalByte_1405075A0(const OptionalByte_1405075A0& other)
    {
        engaged = other.engaged;
        if (engaged)
            value = other.value;
    }
    ~OptionalByte_1405075A0() { engaged = false; }
};

struct Object_1404F26E0
{
    Inner_1404B0A80 first;              // 0x00
    Inner_1404B0A80 second;             // 0x58
    unsigned char kind;                 // 0xB0
    OptionalByte_1405075A0 value;       // 0xB1

    Object_1404F26E0(Object_1404F26E0&& other)
        : first(static_cast<Inner_1404B0A80&&>(other.first)), second(static_cast<Inner_1404B0A80&&>(other.second)),
          kind(other.kind), value(other.value)
    {
    }
};
Object_1404F26E0* sub_00000001404F26E0(Object_1404F26E0* self, Object_1404F26E0* other);   // 0x00000001404F26E0

struct Owner_1405075A0
{
    char pad00[0x38];
    Object_1404F26E0* pBegin;           // 0x38

    void sub_00000001405075A0(unsigned long long nFirst, unsigned long long nSecond);
};

// Swaps two entries through a temporary.
// 0x00000001405075A0
void Owner_1405075A0::sub_00000001405075A0(unsigned long long nFirst, unsigned long long nSecond)
{
    Object_1404F26E0* pFirst = pBegin + nFirst;
    Object_1404F26E0* pSecond = pBegin + nSecond;
    Object_1404F26E0 tTemp(static_cast<Object_1404F26E0&&>(*pFirst));
    sub_00000001404F26E0(pFirst, pSecond);
    sub_00000001404F26E0(pSecond, &tTemp);
}
