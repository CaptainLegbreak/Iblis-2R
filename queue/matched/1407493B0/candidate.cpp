void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs the result is unused and the length is a plain integer here

struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};

struct Optional_140749500
{
    void* pData;
    long long nSize;
    long long nCapacity;
    char aStorage[56];
    bool bSet;
};
Optional_140749500* sub_0000000140749500_Assign(Optional_140749500* pDest, const Optional_140749500* pSrc);   // 0x0000000140749500

// A string whose text and length lead it, with the rest of its buffer after them.
struct Text_1407493B0
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08
    char aRest[0x58 - 0x10];
};

template <typename T>
struct Opt_1407493B0
{
    union
    {
        char cDummy;
        T tValue;
    };
    bool bSet;

    Opt_1407493B0() : bSet(false) {}
};

template <typename T>
inline void SwapOpt(Opt_1407493B0<T>& tLeft, Opt_1407493B0<T>& tRight)
{
    if (tLeft.bSet && tRight.bSet)
    {
        T tOld = tRight.tValue;
        tRight.tValue = tLeft.tValue;
        tLeft.tValue = tOld;
    }
    else if (tLeft.bSet)
    {
        tRight.tValue = tLeft.tValue;
        tRight.bSet = true;
        tLeft.bSet = false;
    }
    else if (tRight.bSet)
    {
        tLeft.tValue = tRight.tValue;
        tLeft.bSet = true;
        tRight.bSet = false;
    }
}

// Copy-and-swap assignment of a scalar optional: the swap leaves the copy holding the old value, which is dropped.
template <typename T>
inline void AssignOpt(Opt_1407493B0<T>& tDest, const Opt_1407493B0<T>& tSrc)
{
    Opt_1407493B0<T> tTemp;
    if (tSrc.bSet)
    {
        tTemp.tValue = tSrc.tValue;
        tTemp.bSet = true;
    }
    SwapOpt(tTemp, tDest);
}

struct Record_1407493B0
{
    char pad00[8];
    unsigned char nKind;                    // 0x08
    char pad09[0x10 - 0x09];
    Text_1407493B0 tFirst;                  // 0x10
    Text_1407493B0 tSecond;                 // 0x68
    char padC0[0x180 - 0xC0];
    int nValue;                             // 0x180
    Opt_1407493B0<int> tOptInt;             // 0x184
    String_14007A040 tName;                 // 0x190
    char pad1B8[0x1E8 - 0x1B8];
    Optional_140749500 tOptString;          // 0x1E8
    long long nValue64;                     // 0x240
    Opt_1407493B0<long long> tOptLong;      // 0x248

    Record_1407493B0& Assign(Record_1407493B0& tOther);
};

__forceinline void AssignText(Text_1407493B0& tDest, const Text_1407493B0& tSrc)
{
    if (&tDest != &tSrc)
        sub_00000001400648B0(&tDest, tSrc.pText, tSrc.nLength);
}

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_1407493B0(int n)
{
    char aBuffer[16];
    aBuffer[n & 15] = 0;
}

// 0x00000001407493B0
Record_1407493B0& Record_1407493B0::Assign(Record_1407493B0& tOther)
{
    DroppedBuffer_1407493B0(3);
    nKind = tOther.nKind;
    AssignText(tFirst, tOther.tFirst);
    AssignText(tSecond, tOther.tSecond);
    nValue = tOther.nValue;
    AssignOpt(tOptInt, tOther.tOptInt);
    tName.MoveFrom(tOther.tName);
    sub_0000000140749500_Assign(&tOptString, &tOther.tOptString);
    nValue64 = tOther.nValue64;
    AssignOpt(tOptLong, tOther.tOptLong);
    return *this;
}
