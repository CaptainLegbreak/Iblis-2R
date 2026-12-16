struct String_000000014005D060
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18

    // 0x000000014005D060
    String_000000014005D060(String_000000014005D060&& other);
};

struct StringArray_14005CB40
{
    String_000000014005D060* pData;             // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Grow(unsigned long long nMinimum);
    void PushBack(String_000000014005D060&& tValue);
};

void sub_000000014005CCC0(StringArray_14005CB40* pArray, unsigned long long nMinimum);   // 0x000000014005CCC0

// Appends a string by moving it in, growing the array first when it is full; a value that lives inside the array is
// found again after the storage moves.
// 0x000000014005CB40
void StringArray_14005CB40::PushBack(String_000000014005D060&& tValue)
{
    long long nIndex = &tValue - pData;
    if (nCount == nCapacity)
        sub_000000014005CCC0(this, nCapacity + 1);
    String_000000014005D060* pEnd = pData + nCount;
    String_000000014005D060* pSource = &tValue;
    if ((unsigned long long)nIndex < nCount)
        pSource = pData + nIndex;
    pEnd->String_000000014005D060::String_000000014005D060(static_cast<String_000000014005D060&&>(*pSource));
    ++nCount;
}
