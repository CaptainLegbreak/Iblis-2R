// A string with a 64-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct String40_1405A1D40
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x40];                 // 0x18

    String40_1405A1D40(String40_1405A1D40&& tOther);   // 0x0000000140088E90
};

struct String9B_1405A1D40
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                         // 0x18

    String9B_1405A1D40(String9B_1405A1D40&& other);   // 0x0000000140088E90
};

struct Vector3_1405A1D40
{
    float x;
    float y;
    float z;
};

// A shared pointer: moving it empties the source.
struct SharedPtr_1405A1D40
{
    void* pObject;
    void* pRep;

    SharedPtr_1405A1D40(SharedPtr_1405A1D40&& tOther);   // 0x0000000140097000
};

struct Block_1405A1D40
{
    unsigned long long a[2];
};

struct Record_1405A1D40
{
    Vector3_1405A1D40 t00;              // 0x00
    Vector3_1405A1D40 t0C;              // 0x0C
    String9B_1405A1D40 t18;               // 0x18
    int nD0;                            // 0xD0
    SharedPtr_1405A1D40 tD8;            // 0xD8
    String40_1405A1D40 tE8;                // 0xE8
    Block_1405A1D40 t140;               // 0x140
    int n150;                           // 0x150
    int n154;                           // 0x154
    bool b158;                          // 0x158

    Record_1405A1D40(Record_1405A1D40&& tOther);
};

// Move constructor, member by member.
// 0x00000001405A1D40
Record_1405A1D40::Record_1405A1D40(Record_1405A1D40&& tOther) = default;
