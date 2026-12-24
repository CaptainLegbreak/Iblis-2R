// A 0x98-byte plain record.
struct Element_140295B30
{
    unsigned long long a[0x98 / 8];
};

struct GrowArray_140295B30
{
    Element_140295B30* pData;                    // 0x00
    unsigned long long nCount;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bFlag : 1;

    void PushBack(const Element_140295B30* pValue);
};
void sub_0000000140295B30(GrowArray_140295B30* pArray, unsigned long long nMinimum);   // 0x0000000140295B30

// Appends a copy of *pValue, which may point into the array itself.
// 0x00000001402959D0
void GrowArray_140295B30::PushBack(const Element_140295B30* pValue)
{
    unsigned long long nIndex = pValue - pData;
    if (nCount == nCapacity)
        sub_0000000140295B30(this, nCapacity + 1);
    Element_140295B30* pSlot = pData + nCount;
    if (nIndex < nCount)
        *pSlot = pData[nIndex];
    else
        *pSlot = *pValue;
    ++nCount;
}
