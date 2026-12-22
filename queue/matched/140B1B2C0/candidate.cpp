// iblis: eh:sc
// Gives an array's memory back to its allocator.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Reset(void* pMemory);
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Array_140B1B2C0
{
    IAllocator* pAllocator;                 // 0x00
    void* pData;                            // 0x08
};

// 0x0000000140B1B2C0
void sub_0000000140B1B2C0(Array_140B1B2C0* pArray) noexcept
{
    pArray->pAllocator->Free(pArray->pData);
}
