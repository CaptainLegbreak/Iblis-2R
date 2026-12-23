// Copies one record into another: two vectors, a string, a value, a member, a second string and five flags.
// (The strings are assigned through 0x140088E90, named MoveFrom in the tree, as 0x1401B0310 assigns them.)
struct SharedPtr_140097000;
SharedPtr_140097000* sub_0000000140097000(SharedPtr_140097000* pThis, SharedPtr_140097000* pOther);   // 0x0000000140097000
// The string type whose assignment the records here reuse.
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct Vector3_1408B75E0
{
    float fX;
    float fY;
    float fZ;
};

struct Member_1408B75E0
{
    long long a[2];
    Member_1408B75E0& operator=(Member_1408B75E0& tRight)
    {
        sub_0000000140097000(reinterpret_cast<SharedPtr_140097000*>(this), reinterpret_cast<SharedPtr_140097000*>(&tRight));
        return *this;
    }
};

// A string with its own local buffer of N bytes.
template <int N>
struct String_1408B75E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[N];                        // 0x18
    String_1408B75E0& operator=(String_1408B75E0& tRight)
    {
        reinterpret_cast<String_140088E90*>(this)->MoveFrom(reinterpret_cast<String_140088E90&>(tRight));
        return *this;
    }
};

struct Record_1408B75E0
{
    Vector3_1408B75E0 tFirst;               // 0x000
    Vector3_1408B75E0 tSecond;              // 0x00C
    String_1408B75E0<0xA0> tName;           // 0x018
    int nD0;                                // 0x0D0
    Member_1408B75E0 tD8;                   // 0x0D8
    String_1408B75E0<0x40> tText;           // 0x0E8
    char b140;                              // 0x140
    char b141;                              // 0x141
    char b142;                              // 0x142
    char b143;                              // 0x143
    char b144;                              // 0x144
};

// The record's compiler-generated copy assignment.
// 0x00000001408B75E0
Record_1408B75E0* sub_00000001408B75E0(Record_1408B75E0* pThis, Record_1408B75E0* pRight)
{
    *pThis = *pRight;
    return pThis;
}
