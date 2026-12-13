// Resets every element of the array to the default value, then frees the storage when the array owns it (a negative
// capacity marks borrowed storage).
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Value_14061F160
{
    float fX;
    float fY;
};
extern const Value_14061F160 g_0000000141658BC0;   // 0x0000000141658BC0

struct Array_14061F160
{
    Value_14061F160* pData;   // 0x00
    unsigned long long nCount;   // 0x08
    long long nCapacity;   // 0x10
};

// 0x000000014061F160
void sub_000000014061F160(Array_14061F160* pArray)
{
    for (Value_14061F160* p = pArray->pData, *pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p)
        *p = g_0000000141658BC0;
    if (pArray->nCapacity >= 0)
    {
        sub_0000000140BB4BD0()->Free(pArray->pData);
        pArray->pData = 0;
    }
}
