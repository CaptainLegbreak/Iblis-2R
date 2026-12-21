struct String_1402A5050
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x9B];                       // 0x18

    String_1402A5050(String_1402A5050&& other);   // 0x00000001402A5050
};

struct Inner_14051EDB0
{
    char* pData;                        // 0x00
    unsigned long long nSize;           // 0x08
    unsigned long long nCapacity : 63;  // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[0x40];                 // 0x18

    Inner_14051EDB0(Inner_14051EDB0&& tOther);   // 0x000000014051EDB0
};

struct Vector3_1408B7500
{
    float fX;
    float fY;
    float fZ;
};

// A shared pointer: the object and its control block, both taken over on a move.
struct SharedPtr_1408B7500
{
    void* pObject;
    void* pControl;

    SharedPtr_1408B7500(SharedPtr_1408B7500&& other) : pObject(other.pObject), pControl(other.pControl)
    {
        other.pObject = nullptr;
        other.pControl = nullptr;
    }
};

struct Record_1408B7500
{
    Vector3_1408B7500 tFirst;           // 0x00
    Vector3_1408B7500 tSecond;          // 0x0C
    String_1402A5050 tName;             // 0x18
    int n0D0;                           // 0xD0
    SharedPtr_1408B7500 tShared;        // 0xD8
    Inner_14051EDB0 tText;              // 0xE8
    bool b140;                          // 0x140
    bool b141;                          // 0x141
    bool b142;                          // 0x142
    bool b143;                          // 0x143
    bool b144;                          // 0x144

    Record_1408B7500(Record_1408B7500&& other);
};

// Member-wise move constructor.
// 0x00000001408B7500
Record_1408B7500::Record_1408B7500(Record_1408B7500&& other) = default;
