// A string with a 64-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct String40_140533410
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x40];                 // 0x18

    String40_140533410(String40_140533410&& tOther);   // 0x000000014007A040
};

struct String9B_140533410
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                         // 0x18

    String9B_140533410(String9B_140533410&& other);   // 0x000000014007A040
};

struct Vector3_140533410
{
    float x;
    float y;
    float z;
};

// A shared pointer: moving it empties the source.
struct SharedPtr_140533410
{
    void* pObject;
    void* pRep;

    SharedPtr_140533410(SharedPtr_140533410&& tOther);   // 0x00000001400869B0
};

struct Block_140533410
{
    unsigned long long a[2];
};

struct Record_140533410
{
    Vector3_140533410 t00;              // 0x00
    Vector3_140533410 t0C;              // 0x0C
    String9B_140533410 t18;               // 0x18
    int nD0;                            // 0xD0
    SharedPtr_140533410 tD8;            // 0xD8
    String40_140533410 tE8;                // 0xE8
    Block_140533410 t140;               // 0x140
    int n150;                           // 0x150
    int n154;                           // 0x154
    bool b158;                          // 0x158

    Record_140533410(Record_140533410&& tOther);
};

// Move constructor, member by member.
// 0x0000000140533410
Record_140533410::Record_140533410(Record_140533410&& tOther) = default;
