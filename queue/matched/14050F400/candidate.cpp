// Move constructor of a 0x290-byte record: a leading value, two inline-buffer strings of each kind, a 64-byte block
// of plain data, two move-only pointer pairs and a trailing byte.

struct String9B_14050F400
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                       // 0x18

    String9B_14050F400(String9B_14050F400&& tOther);   // 0x000000014007A040
};

// A string with a 64-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct String40_14050F400
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x40];                 // 0x18

    String40_14050F400(String40_14050F400&& tOther);   // 0x000000014007A040
};

// Two pointers owned together; moving takes both and clears them in the source.
struct OwnedPair_14050F400
{
    void* pFirst;                               // 0x00
    void* pSecond;                              // 0x08

    OwnedPair_14050F400(OwnedPair_14050F400&& tOther);   // 0x00000001400869B0
};

struct Block_14050F400
{
    unsigned long long aValues[8];              // 0x00
};

struct Record_14050F400
{
    unsigned long long nValue;                  // 0x000
    String9B_14050F400 tName;                     // 0x008
    String40_14050F400 tFirst;                     // 0x0C0
    String40_14050F400 tSecond;                    // 0x118
    Block_14050F400 tBlock;                     // 0x170
    String9B_14050F400 tPath;                     // 0x1B0
    OwnedPair_14050F400 tPairA;                 // 0x268
    OwnedPair_14050F400 tPairB;                 // 0x278
    unsigned char nFlag;                        // 0x288

    Record_14050F400(Record_14050F400&& tOther);
};

// 0x000000014050F400
Record_14050F400::Record_14050F400(Record_14050F400&& tOther) = default;
