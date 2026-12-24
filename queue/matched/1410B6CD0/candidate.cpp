struct Function_1410B6CD0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18
};

struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pDest, Storage_14006E5A0* pSource);   // 0x000000014006E5A0

struct Array_C2D740
{
    Function_1410B6CD0* pData;             // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Grow(unsigned long long nMinimum);
    void PushBack(Function_1410B6CD0&& tValue);
};

void sub_0000000140BB2850(Array_C2D740* pArray, unsigned long long nMinimum);   // 0x0000000140BB2850

// Appends a string by moving it in, growing the array first when it is full; a value that lives inside the array is
// found again after the storage moves.
// 0x00000001410B6CD0
void Array_C2D740::PushBack(Function_1410B6CD0&& tValue)
{
    long long nIndex = &tValue - pData;
    if (nCount == nCapacity)
        sub_0000000140BB2850(this, nCapacity + 1);
    Function_1410B6CD0* pEnd = pData + nCount;
    Function_1410B6CD0* pSource = &tValue;
    if ((unsigned long long)nIndex < nCount)
        pSource = pData + nIndex;
    *(unsigned long long*)pEnd = 1;
    sub_000000014006E5A0((Storage_14006E5A0*)pEnd, (Storage_14006E5A0*)pSource);
    ++nCount;
}
