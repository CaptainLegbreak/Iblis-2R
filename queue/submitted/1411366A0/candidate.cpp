struct String_0000000141137420
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[48];                           // 0x18

    // 0x0000000141137420
    String_0000000141137420(String_0000000141137420&& other);
};

struct StringArray_1411366A0
{
    String_0000000141137420* pData;             // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Grow(unsigned long long nMinimum);
    void PushBack(String_0000000141137420&& tValue);
};

void sub_0000000141136740(StringArray_1411366A0* pArray, unsigned long long nMinimum);   // 0x0000000141136740

// Appends a string by moving it in, growing the array first when it is full; a value that lives inside the array is
// found again after the storage moves.
// 0x00000001411366A0
void StringArray_1411366A0::PushBack(String_0000000141137420&& tValue)
{
    long long nIndex = &tValue - pData;
    if (nCount == nCapacity)
        sub_0000000141136740(this, nCapacity + 1);
    String_0000000141137420* pEnd = pData + nCount;
    String_0000000141137420* pSource = &tValue;
    if ((unsigned long long)nIndex < nCount)
        pSource = pData + nIndex;
    pEnd->String_0000000141137420::String_0000000141137420(static_cast<String_0000000141137420&&>(*pSource));
    ++nCount;
}
