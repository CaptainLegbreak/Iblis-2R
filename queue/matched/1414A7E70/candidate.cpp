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
IAllocator** sub_00000001414A7E10();   // 0x00000001414A7E10
// iblis: differs this unit's own view of the types; same registers and sizes

struct Owner_1414A7E70
{
    void* pMemory;                          // 0x00
};

// 0x00000001414A7E70
void sub_00000001414A7E70(Owner_1414A7E70* pOwner) noexcept
{
    if (pOwner->pMemory)
        (*sub_00000001414A7E10())->Free(pOwner->pMemory);
}
