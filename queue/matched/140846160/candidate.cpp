// Copies one record into another: two vectors, a string, a value, a member, a second string and five flags.
// (The strings are assigned through 0x14007A040, named MoveFrom in the tree, as 0x1401729C0 assigns them.)
struct SharedPtr_1400869B0;
SharedPtr_1400869B0* sub_00000001400869B0(SharedPtr_1400869B0* pThis, SharedPtr_1400869B0* pOther);   // 0x00000001400869B0
// The string type whose assignment the records here reuse.
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct Vector3_140846160
{
    float fX;
    float fY;
    float fZ;
};

struct Member_140846160
{
    long long a[2];
    Member_140846160& operator=(Member_140846160& tRight)
    {
        sub_00000001400869B0(reinterpret_cast<SharedPtr_1400869B0*>(this), reinterpret_cast<SharedPtr_1400869B0*>(&tRight));
        return *this;
    }
};

// A string with its own local buffer of N bytes.
template <int N>
struct String_140846160
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[N];                        // 0x18
    String_140846160& operator=(String_140846160& tRight)
    {
        reinterpret_cast<String_14007A040*>(this)->MoveFrom(reinterpret_cast<String_14007A040&>(tRight));
        return *this;
    }
};

struct Record_140846160
{
    Vector3_140846160 tFirst;               // 0x000
    Vector3_140846160 tSecond;              // 0x00C
    String_140846160<0xA0> tName;           // 0x018
    int nD0;                                // 0x0D0
    Member_140846160 tD8;                   // 0x0D8
    String_140846160<0x40> tText;           // 0x0E8
    char b140;                              // 0x140
    char b141;                              // 0x141
    char b142;                              // 0x142
    char b143;                              // 0x143
    char b144;                              // 0x144
};

// The record's compiler-generated copy assignment.
// 0x0000000140846160
Record_140846160* sub_0000000140846160(Record_140846160* pThis, Record_140846160* pRight)
{
    *pThis = *pRight;
    return pThis;
}
