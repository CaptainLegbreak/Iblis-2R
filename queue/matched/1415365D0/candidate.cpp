// iblis: eh:sc
// Gives the memory back when it came from the allocator.
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Reset(void* pMemory);
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator** sub_0000000141536450();   // 0x0000000141536450
// iblis: differs this unit's own view of the types; same registers and sizes

struct Owner_1415365D0
{
    void* pMemory;                          // 0x00
    int nKind;                              // 0x08
};

// 0x00000001415365D0
void sub_00000001415365D0(Owner_1415365D0* pOwner) noexcept
{
    if (pOwner->pMemory && pOwner->nKind == 1)
        (*sub_0000000141536450())->Reset(pOwner->pMemory);
}
