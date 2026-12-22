struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x40];                 // 0x18

    Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0
    ~Inner_14051EDB0()
    {
        if (!bLocal)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

// An optional byte: its value and whether it is set.
struct OptionalByte_140575FB0
{
    unsigned char value;
    bool engaged;

    OptionalByte_140575FB0(const OptionalByte_140575FB0& other)
    {
        engaged = other.engaged;
        if (engaged)
            value = other.value;
    }
    ~OptionalByte_140575FB0() { engaged = false; }
};

struct Object_140561160
{
    Inner_14051EDB0 first;              // 0x00
    Inner_14051EDB0 second;             // 0x58
    unsigned char kind;                 // 0xB0
    OptionalByte_140575FB0 value;       // 0xB1

    Object_140561160(Object_140561160&& other)
        : first(static_cast<Inner_14051EDB0&&>(other.first)), second(static_cast<Inner_14051EDB0&&>(other.second)),
          kind(other.kind), value(other.value)
    {
    }
};
Object_140561160* sub_0000000140561160(Object_140561160* self, Object_140561160* other);   // 0x0000000140561160

struct Owner_140575FB0
{
    char pad00[0x38];
    Object_140561160* pBegin;           // 0x38

    void sub_0000000140575FB0(unsigned long long nFirst, unsigned long long nSecond);
};

// Swaps two entries through a temporary.
// 0x0000000140575FB0
void Owner_140575FB0::sub_0000000140575FB0(unsigned long long nFirst, unsigned long long nSecond)
{
    Object_140561160* pFirst = pBegin + nFirst;
    Object_140561160* pSecond = pBegin + nSecond;
    Object_140561160 tTemp(static_cast<Object_140561160&&>(*pFirst));
    sub_0000000140561160(pFirst, pSecond);
    sub_0000000140561160(pSecond, &tTemp);
}
