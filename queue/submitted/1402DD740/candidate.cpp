// A 0x98-byte plain record.
struct Element_1402DD8A0
{
    unsigned long long a[0x98 / 8];
};

struct GrowArray_1402DD8A0
{
    Element_1402DD8A0* pData;                    // 0x00
    unsigned long long nCount;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bFlag : 1;

    void PushBack(const Element_1402DD8A0* pValue);
};
void sub_00000001402DD8A0(GrowArray_1402DD8A0* pArray, unsigned long long nMinimum);   // 0x00000001402DD8A0

// Appends a copy of *pValue, which may point into the array itself.
// 0x00000001402DD740
void GrowArray_1402DD8A0::PushBack(const Element_1402DD8A0* pValue)
{
    unsigned long long nIndex = pValue - pData;
    if (nCount == nCapacity)
        sub_00000001402DD8A0(this, nCapacity + 1);
    Element_1402DD8A0* pSlot = pData + nCount;
    if (nIndex < nCount)
        *pSlot = pData[nIndex];
    else
        *pSlot = *pValue;
    ++nCount;
}
