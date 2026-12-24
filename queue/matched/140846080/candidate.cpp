struct String_14025D300
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                       // 0x18

    String_14025D300(String_14025D300&& other);   // 0x000000014025D300
};

struct Inner_1404B0A80
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x40];                 // 0x18

    Inner_1404B0A80(Inner_1404B0A80&& tOther);   // 0x00000001404B0A80
};

struct Vector3_140846080
{
    float fX;
    float fY;
    float fZ;
};

// A shared pointer: the object and its control block, both taken over on a move.
struct SharedPtr_140846080
{
    void* pObject;
    void* pControl;

    SharedPtr_140846080(SharedPtr_140846080&& other) : pObject(other.pObject), pControl(other.pControl)
    {
        other.pObject = nullptr;
        other.pControl = nullptr;
    }
};

struct Record_140846080
{
    Vector3_140846080 tFirst;           // 0x00
    Vector3_140846080 tSecond;          // 0x0C
    String_14025D300 tName;             // 0x18
    int n0D0;                           // 0xD0
    SharedPtr_140846080 tShared;        // 0xD8
    Inner_1404B0A80 tText;              // 0xE8
    bool b140;                          // 0x140
    bool b141;                          // 0x141
    bool b142;                          // 0x142
    bool b143;                          // 0x143
    bool b144;                          // 0x144

    Record_140846080(Record_140846080&& other);
};

// Member-wise move constructor.
// 0x0000000140846080
Record_140846080::Record_140846080(Record_140846080&& other) = default;
