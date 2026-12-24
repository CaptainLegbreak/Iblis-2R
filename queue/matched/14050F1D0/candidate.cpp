// Move constructor of a 0x290-byte record: a leading value, two inline-buffer strings of each kind, a 64-byte block
// of plain data, two move-only pointer pairs and a trailing byte.

struct String_14025D300
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                       // 0x18

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
};

// A string with a 64-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_1404B0A80
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x40];                 // 0x18

    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
};

// Two pointers owned together; moving takes both and clears them in the source.
struct OwnedPair_14050F1D0
{
    void* pFirst;                               // 0x00
    void* pSecond;                              // 0x08

    OwnedPair_14050F1D0(OwnedPair_14050F1D0&& tOther) : pFirst(tOther.pFirst), pSecond(tOther.pSecond)
    {
        tOther.pFirst = nullptr;
        tOther.pSecond = nullptr;
    }
};

struct Block_14050F1D0
{
    unsigned long long aValues[8];              // 0x00
};

struct Record_14050F1D0
{
    unsigned long long nValue;                  // 0x000
    String_14025D300 tName;                     // 0x008
    Inner_1404B0A80 tFirst;                     // 0x0C0
    Inner_1404B0A80 tSecond;                    // 0x118
    Block_14050F1D0 tBlock;                     // 0x170
    String_14025D300 tPath;                     // 0x1B0
    OwnedPair_14050F1D0 tPairA;                 // 0x268
    OwnedPair_14050F1D0 tPairB;                 // 0x278
    unsigned char nFlag;                        // 0x288

    Record_14050F1D0(Record_14050F1D0&& tOther);
};

// 0x000000014050F1D0
Record_14050F1D0::Record_14050F1D0(Record_14050F1D0&& tOther) = default;
