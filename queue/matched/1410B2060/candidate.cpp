struct String_00000001410B2DE0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[48];                           // 0x18

    // 0x00000001410B2DE0
    String_00000001410B2DE0(String_00000001410B2DE0&& other);
};

struct StringArray_1410B2060
{
    String_00000001410B2DE0* pData;             // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Grow(unsigned long long nMinimum);
    void PushBack(String_00000001410B2DE0&& tValue);
};

void sub_00000001410B2100(StringArray_1410B2060* pArray, unsigned long long nMinimum);   // 0x00000001410B2100

// Appends a string by moving it in, growing the array first when it is full; a value that lives inside the array is
// found again after the storage moves.
// 0x00000001410B2060
void StringArray_1410B2060::PushBack(String_00000001410B2DE0&& tValue)
{
    long long nIndex = &tValue - pData;
    if (nCount == nCapacity)
        sub_00000001410B2100(this, nCapacity + 1);
    String_00000001410B2DE0* pEnd = pData + nCount;
    String_00000001410B2DE0* pSource = &tValue;
    if ((unsigned long long)nIndex < nCount)
        pSource = pData + nIndex;
    pEnd->String_00000001410B2DE0::String_00000001410B2DE0(static_cast<String_00000001410B2DE0&&>(*pSource));
    ++nCount;
}
