#include <new>

struct String_000000014005D060
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_000000014005D060(String_000000014005D060&& other);   // 0x000000014005D060
};

struct StringPair_1405284E0
{
    String_000000014005D060 tFirst;             // 0x00
    String_000000014005D060 tSecond;            // 0x28

    StringPair_1405284E0(StringPair_1405284E0&& tOther)
        : tFirst(static_cast<String_000000014005D060&&>(tOther.tFirst)),
          tSecond(static_cast<String_000000014005D060&&>(tOther.tSecond))
    {
    }
};

struct StringPairArray_1405284E0
{
    StringPair_1405284E0* pData;                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void PushBack(StringPair_1405284E0&& tValue);
};

struct Array_C2D740;
void sub_00000001404CA750(Array_C2D740* pArray, unsigned long long nMinimum);   // 0x00000001404CA750
// iblis: differs this unit's own view of the types; same registers and sizes

// Appends a pair of strings by moving it in, growing the array first when it is full; a value that lives inside the array
// is found again after the storage moves.
// 0x00000001405284E0
void StringPairArray_1405284E0::PushBack(StringPair_1405284E0&& tValue)
{
    long long nIndex = &tValue - pData;
    if (nCount == nCapacity)
        sub_00000001404CA750((Array_C2D740*)this, nCapacity + 1);
    struct { StringPair_1405284E0* v; } tEnd = {pData + nCount};
    StringPair_1405284E0*& pEnd = tEnd.v;
    StringPair_1405284E0* pSource = &tValue;
    if ((unsigned long long)nIndex < nCount)
        pSource = pData + nIndex;
    new (pEnd) StringPair_1405284E0(static_cast<StringPair_1405284E0&&>(*pSource));
    ++nCount;
}
