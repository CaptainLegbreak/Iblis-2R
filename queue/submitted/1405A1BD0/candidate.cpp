// A string with a 64-byte buffer inside it; the capacity's high bit marks the inline buffer.
struct Inner_14051EDB0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x40];                 // 0x18

    Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0
};

struct String_1402A5050
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                         // 0x18

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
};

struct Vector3_1405A1BD0
{
    float x;
    float y;
    float z;
};

// A shared pointer: moving it empties the source.
struct SharedPtr_1405A1BD0
{
    void* pObject;
    void* pRep;

    SharedPtr_1405A1BD0(SharedPtr_1405A1BD0&& tOther)
        : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
};

struct Block_1405A1BD0
{
    unsigned long long a[2];
};

struct Record_1405A1BD0
{
    Vector3_1405A1BD0 t00;              // 0x00
    Vector3_1405A1BD0 t0C;              // 0x0C
    String_1402A5050 t18;               // 0x18
    int nD0;                            // 0xD0
    SharedPtr_1405A1BD0 tD8;            // 0xD8
    Inner_14051EDB0 tE8;                // 0xE8
    Block_1405A1BD0 t140;               // 0x140
    int n150;                           // 0x150
    int n154;                           // 0x154
    bool b158;                          // 0x158

    Record_1405A1BD0(Record_1405A1BD0&& tOther);
};

// Move constructor, member by member.
// 0x00000001405A1BD0
Record_1405A1BD0::Record_1405A1BD0(Record_1405A1BD0&& tOther) = default;
