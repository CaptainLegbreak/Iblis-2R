struct Function_14113B310
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                           // 0x18
};

struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pDest, Storage_1400781C0* pSource);   // 0x00000001400781C0

struct Array_C2D740
{
    Function_14113B310* pData;             // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Grow(unsigned long long nMinimum);
    void PushBack(Function_14113B310&& tValue);
};

void sub_0000000140C2D740(Array_C2D740* pArray, unsigned long long nMinimum);   // 0x0000000140C2D740

// Appends a string by moving it in, growing the array first when it is full; a value that lives inside the array is
// found again after the storage moves.
// 0x000000014113B310
void Array_C2D740::PushBack(Function_14113B310&& tValue)
{
    long long nIndex = &tValue - pData;
    if (nCount == nCapacity)
        sub_0000000140C2D740(this, nCapacity + 1);
    Function_14113B310* pEnd = pData + nCount;
    Function_14113B310* pSource = &tValue;
    if ((unsigned long long)nIndex < nCount)
        pSource = pData + nIndex;
    *(unsigned long long*)pEnd = 1;
    sub_00000001400781C0((Storage_1400781C0*)pEnd, (Storage_1400781C0*)pSource);
    ++nCount;
}
