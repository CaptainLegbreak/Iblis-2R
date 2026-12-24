struct GlobalAllocator_140906860
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0
struct Array_1407D2E40;
struct Array_1407D2E40
{
    ~Array_1407D2E40();   // 0x00000001407D2E40
};
struct Entry_140906860
{
    void* pKey;   // 0x00
    char aMember[0x18];   // 0x08
};
struct Array_140906860
{
    Entry_140906860* pData;   // 0x00
    long long nCount;   // 0x08
    long long nCapacity;   // 0x10, negative when the storage is not owned
};
// 0x0000000140906860
void sub_0000000140906860(Array_140906860* pArray)
{
    Entry_140906860* pEntry = pArray->pData;
    Entry_140906860* pEnd = pEntry + pArray->nCount;
    for (; pEntry != pEnd; ++pEntry)
        ((Array_1407D2E40*)pEntry->aMember)->~Array_1407D2E40();
    if (pArray->nCapacity < 0)
        return;
    if (pArray->pData)
        reinterpret_cast<GlobalAllocator_140906860*>(&g_0000000141C1DCD0)->Free(pArray->pData);
    pArray->pData = nullptr;
}
