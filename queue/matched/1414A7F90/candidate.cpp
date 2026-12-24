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
IAllocator** sub_00000001414A7E10();   // 0x00000001414A7E10
// iblis: differs this unit's own view of the types; same registers and sizes

struct Owner_1414A7F90
{
    void* pMemory;                          // 0x00
    int nKind;                              // 0x08
};

// 0x00000001414A7F90
void sub_00000001414A7F90(Owner_1414A7F90* pOwner) noexcept
{
    if (pOwner->pMemory && pOwner->nKind == 1)
        (*sub_00000001414A7E10())->Reset(pOwner->pMemory);
}
