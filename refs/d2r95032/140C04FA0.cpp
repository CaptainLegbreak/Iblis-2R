#include <new>

struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};

struct String_140C04FA0
{
    long long aData[11];

    String_140C04FA0& operator=(String_140C04FA0& tRight)
    {
        reinterpret_cast<String_140088E90*>(this)->MoveFrom(reinterpret_cast<String_140088E90&>(tRight));
        return *this;
    }
};

struct ShortString_140C04FA0
{
    long long aData[6];

    ShortString_140C04FA0& operator=(ShortString_140C04FA0& tRight)
    {
        reinterpret_cast<String_140088E90*>(this)->MoveFrom(reinterpret_cast<String_140088E90&>(tRight));
        return *this;
    }
};

// An optional value: assignment copies or constructs the value, or clears it.
template <class T>
struct Optional_140C04FA0
{
    T tValue;
    bool bEngaged;

    Optional_140C04FA0& operator=(const Optional_140C04FA0& tOther)
    {
        Optional_140C04FA0 tCopy;
        bool bHas = tOther.bEngaged;
        if (bHas)
        {
            if (bEngaged)
            {
                tValue = tOther.tValue;
                return *this;
            }
            tCopy.tValue = tOther.tValue;
        }
        if (bHas)
        {
            tValue = tCopy.tValue;
            bEngaged = true;
        }
        else if (bEngaged)
            bEngaged = false;
        return *this;
    }
};

struct Record_140C04FA0
{
    String_140C04FA0 tFirst;                // 0x00
    String_140C04FA0 tSecond;               // 0x58
    ShortString_140C04FA0 tThird;           // 0xB0
    Optional_140C04FA0<long long> tOptionalE0;   // 0xE0
    Optional_140C04FA0<long long> tOptionalF0;   // 0xF0
    bool b100;                              // 0x100
    int n104;                               // 0x104
    int n108;                               // 0x108
    int n10C;                               // 0x10C
    bool b110;                              // 0x110
    bool b111;                              // 0x111
    bool b112;                              // 0x112
    bool b113;                              // 0x113
    bool b114;                              // 0x114
    bool b115;                              // 0x115
    bool b116;                              // 0x116
    bool b117;                              // 0x117
    int n118;                               // 0x118
    int n11C;                               // 0x11C
};

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_140C04FA0(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// The record's compiler-generated copy assignment.
// 0x0000000140C04FA0
Record_140C04FA0* sub_0000000140C04FA0(Record_140C04FA0* pThis, Record_140C04FA0* pRight)
{
    DroppedBuffer_140C04FA0(3);
    *pThis = *pRight;
    return pThis;
}
