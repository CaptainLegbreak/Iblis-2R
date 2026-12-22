// iblis: eh:sc
// Frees the memory an owner holds.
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

struct Owner_1415364B0
{
    void* pMemory;                          // 0x00
};

// 0x00000001415364B0
void sub_00000001415364B0(Owner_1415364B0* pOwner) noexcept
{
    if (pOwner->pMemory)
        (*sub_0000000141536450())->Free(pOwner->pMemory);
}
