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

struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct Point_14059BFA0
{
    float x, y;
};

// An entry: a name and three values.
#pragma pack(push, 4)
struct Entry_14059BFA0
{
    Inner_14051EDB0 tName;              // 0x00
    int nValue;                         // 0x58
    double dValue;                      // 0x5C
    int nExtra;                         // 0x64

    Entry_14059BFA0(Entry_14059BFA0&& tOther)
        : tName(static_cast<Inner_14051EDB0&&>(tOther.tName))
    {
        nValue = tOther.nValue;
        dValue = tOther.dValue;
        nExtra = tOther.nExtra;
    }
    Entry_14059BFA0& operator=(Entry_14059BFA0&& tOther)
    {
        ((String_140088E90*)&tName)->MoveFrom(*(String_140088E90*)&tOther.tName);
        nValue = tOther.nValue;
        dValue = tOther.dValue;
        nExtra = tOther.nExtra;
        return *this;
    }
};
#pragma pack(pop)

struct Owner_14059BFA0
{
    char pad00[0x38];
    Entry_14059BFA0* pBegin;            // 0x38
    Entry_14059BFA0* pEnd;              // 0x40

    void sub_000000014059BFA0(unsigned long long nIndex);
};

// Removes an entry by moving the last one into its place.
// 0x000000014059BFA0
void Owner_14059BFA0::sub_000000014059BFA0(unsigned long long nIndex)
{
    Entry_14059BFA0 tLast(static_cast<Entry_14059BFA0&&>(pEnd[-1]));
    pBegin[nIndex] = static_cast<Entry_14059BFA0&&>(tLast);
    pEnd[-1].~Entry_14059BFA0();
    --pEnd;
}
