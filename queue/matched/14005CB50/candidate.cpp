struct String_000000014005D040
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    // 0x000000014005D040
    String_000000014005D040(String_000000014005D040&& other);
};

struct Array_14005CE30
{
    String_000000014005D040* pData;             // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Grow(unsigned long long nMinimum);
    void PushBack(String_000000014005D040&& tValue);
};

void sub_000000014005CCD0(Array_14005CE30* pArray, unsigned long long nRequired);   // 0x000000014005CCD0

// Appends a string by moving it in, growing the array first when it is full; a value that lives inside the array is
// found again after the storage moves.
// 0x000000014005CB50
void Array_14005CE30::PushBack(String_000000014005D040&& tValue)
{
    long long nIndex = &tValue - pData;
    if (nCount == nCapacity)
        sub_000000014005CCD0(this, nCapacity + 1);
    String_000000014005D040* pEnd = pData + nCount;
    String_000000014005D040* pSource = &tValue;
    if ((unsigned long long)nIndex < nCount)
        pSource = pData + nIndex;
    pEnd->String_000000014005D040::String_000000014005D040(static_cast<String_000000014005D040&&>(*pSource));
    ++nCount;
}
