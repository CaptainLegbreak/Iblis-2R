// iblis: std:c++17
// Appends a copy of an element to a vector, growing it first when it is full; an element that lives in the vector itself is
// copied from its new place.
struct Element_140C82560
{
    unsigned int aData[0x144 / 4];
};
struct Grow_0000000140221990;
void sub_0000000140221990(Grow_0000000140221990* pThis, unsigned long long nCount);   // 0x0000000140221990

struct Vector_140C82560
{
    Element_140C82560* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;

    void PushBack(const Element_140C82560& tValue);
};

// 0x0000000140C82560
void Vector_140C82560::PushBack(const Element_140C82560& tValue)
{
    unsigned long long nIndex = &tValue - pData;
    if (nSize == nCapacity)
        sub_0000000140221990((Grow_0000000140221990*)this, nCapacity + 1);
    Element_140C82560* pDst = pData + nSize;
    if (nIndex < nSize)
        *pDst = pData[nIndex];
    else
        *pDst = tValue;
    ++nSize;
}
