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

struct String_14025D300
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                         // 0x18

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
};

struct Vector3_1405332A0
{
    float x;
    float y;
    float z;
};

// A shared pointer: moving it empties the source.
struct SharedPtr_1405332A0
{
    void* pObject;
    void* pRep;

    SharedPtr_1405332A0(SharedPtr_1405332A0&& tOther)
        : pObject(tOther.pObject), pRep(tOther.pRep)
    {
        tOther.pObject = nullptr;
        tOther.pRep = nullptr;
    }
};

struct Block_1405332A0
{
    unsigned long long a[2];
};

struct Record_1405332A0
{
    Vector3_1405332A0 t00;              // 0x00
    Vector3_1405332A0 t0C;              // 0x0C
    String_14025D300 t18;               // 0x18
    int nD0;                            // 0xD0
    SharedPtr_1405332A0 tD8;            // 0xD8
    Inner_1404B0A80 tE8;                // 0xE8
    Block_1405332A0 t140;               // 0x140
    int n150;                           // 0x150
    int n154;                           // 0x154
    bool b158;                          // 0x158

    Record_1405332A0(Record_1405332A0&& tOther);
};

// Move constructor, member by member.
// 0x00000001405332A0
Record_1405332A0::Record_1405332A0(Record_1405332A0&& tOther) = default;
