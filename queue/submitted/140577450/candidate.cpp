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

struct Point_140577450
{
    float x, y;
};

// An entry: a name, three values and a flag.
#pragma pack(push, 4)
struct Entry_140577450
{
    Inner_14051EDB0 tName;              // 0x00
    int nValue;                         // 0x58
    double dValue;                      // 0x5C
    int nExtra;                         // 0x64
    unsigned char nFlag;                // 0x68
    char aPad69[0x70 - 0x69];

    Entry_140577450(Entry_140577450&& tOther)
        : tName(static_cast<Inner_14051EDB0&&>(tOther.tName))
    {
        nValue = tOther.nValue;
        dValue = tOther.dValue;
        nExtra = tOther.nExtra;
        nFlag = tOther.nFlag;
    }
    Entry_140577450& operator=(Entry_140577450&& tOther)
    {
        ((String_140088E90*)&tName)->MoveFrom(*(String_140088E90*)&tOther.tName);
        nValue = tOther.nValue;
        dValue = tOther.dValue;
        nExtra = tOther.nExtra;
        nFlag = tOther.nFlag;
        return *this;
    }
};
#pragma pack(pop)

struct Owner_140577450
{
    char pad00[0x38];
    Entry_140577450* pBegin;            // 0x38
    Entry_140577450* pEnd;              // 0x40

    void sub_0000000140577450(unsigned long long nIndex);
};

// Removes an entry by moving the last one into its place.
// 0x0000000140577450
void Owner_140577450::sub_0000000140577450(unsigned long long nIndex)
{
    Entry_140577450 tLast(static_cast<Entry_140577450&&>(pEnd[-1]));
    pBegin[nIndex] = static_cast<Entry_140577450&&>(tLast);
    pEnd[-1].~Entry_140577450();
    --pEnd;
}
