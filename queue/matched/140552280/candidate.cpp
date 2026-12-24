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

struct Block_140552280
{
    unsigned long long a[2];
};

struct Record_140552280
{
    Inner_1404B0A80 t00;                // 0x00
    Inner_1404B0A80 t58;                // 0x58
    Inner_1404B0A80 tB0;                // 0xB0
    Block_140552280 t108;               // 0x108
    int n118;                           // 0x118
    int n11C;                           // 0x11C
    int n120;                           // 0x120
    bool b124;                          // 0x124
    bool b125;                          // 0x125
    bool b126;                          // 0x126
    int n128;                           // 0x128
    int n12C;                           // 0x12C
    int n130;                           // 0x130

    Record_140552280(Record_140552280&& tOther);
};

// Move constructor, member by member.
// 0x0000000140552280
Record_140552280::Record_140552280(Record_140552280&& tOther) = default;
