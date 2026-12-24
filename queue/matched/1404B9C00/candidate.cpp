#include <new>

struct String_000000014005D040
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    String_000000014005D040(String_000000014005D040&& other);   // 0x000000014005D040
};

struct StringPair_1404B9C00
{
    String_000000014005D040 tFirst;             // 0x00
    String_000000014005D040 tSecond;            // 0x28

    StringPair_1404B9C00(StringPair_1404B9C00&& tOther)
        : tFirst(static_cast<String_000000014005D040&&>(tOther.tFirst)),
          tSecond(static_cast<String_000000014005D040&&>(tOther.tSecond))
    {
    }
};

struct StringPairArray_1404B9C00
{
    StringPair_1404B9C00* pData;                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void PushBack(StringPair_1404B9C00&& tValue);
};

struct Array_C2D740;
void sub_000000014047E320(Array_C2D740* pArray, unsigned long long nMinimum);   // 0x000000014047E320
// iblis: differs this unit's own view of the types; same registers and sizes

// Appends a pair of strings by moving it in, growing the array first when it is full; a value that lives inside the array
// is found again after the storage moves.
// 0x00000001404B9C00
void StringPairArray_1404B9C00::PushBack(StringPair_1404B9C00&& tValue)
{
    long long nIndex = &tValue - pData;
    if (nCount == nCapacity)
        sub_000000014047E320((Array_C2D740*)this, nCapacity + 1);
    struct { StringPair_1404B9C00* v; } tEnd = {pData + nCount};
    StringPair_1404B9C00*& pEnd = tEnd.v;
    StringPair_1404B9C00* pSource = &tValue;
    if ((unsigned long long)nIndex < nCount)
        pSource = pData + nIndex;
    new (pEnd) StringPair_1404B9C00(static_cast<StringPair_1404B9C00&&>(*pSource));
    ++nCount;
}
