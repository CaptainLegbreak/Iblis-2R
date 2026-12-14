struct Array_14008D8A0
{
    void** pData;                           // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit is a flag

    void Grow(unsigned long long nCapacity);   // 0x000000014008DE20
    void PushBack(void* const& value);
};



// Appends a copy of value, which may live in the array itself.
// 0x000000014008D8A0
void Array_14008D8A0::PushBack(void* const& value)
{
    unsigned long long nIndex = &value - pData;
    unsigned long long nCap = nCapacity & 0x7FFFFFFFFFFFFFFFull;
    if (nSize == nCap)
        Grow(nCap + 1);

    void** pSlot = &pData[nSize];
    const void* const* pSource = &value;
    if (nIndex < nSize)
        pSource = &pData[nIndex];
    *pSlot = *(void**)pSource;
    ++nSize;
}
