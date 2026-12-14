// Appends a 4-byte value to the inline vector, growing it first when full; a value that lives inside the vector is
// re-read from its new place after the growth.
struct Vector_1400AD110
{
    int* pData;
    unsigned long long nSize;   // 0x08
    unsigned long long nCapacity;   // 0x10 (top bit: inline storage)
};
void sub_00000001400AD4E0(Vector_1400AD110* pVector, unsigned long long nCapacity);   // 0x00000001400AD4E0

// 0x00000001400AD110
void sub_00000001400AD110(Vector_1400AD110* pVector, const int* pValue)
{
    unsigned long long nIndex = pValue - pVector->pData;
    if (pVector->nSize == (pVector->nCapacity & 0x7FFFFFFFFFFFFFFFull))
    {
        sub_00000001400AD4E0(pVector, (pVector->nCapacity & 0x7FFFFFFFFFFFFFFFull) + 1);
    }
    int* pEnd = pVector->pData + pVector->nSize;
    if (nIndex < pVector->nSize)
    {
        pValue = pVector->pData + nIndex;
    }
    *pEnd = *pValue;
    ++pVector->nSize;
}
