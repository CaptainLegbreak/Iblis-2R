// iblis: eh:sc
// Destroys the member at 0x10, then gives the memory back when it came from the allocator.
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
void sub_00000001414A83A0(void* pMember) noexcept;   // 0x00000001414A83A0

struct Memory_1414A8B40
{
    void* pMemory;                          // 0x00
    int nKind;                              // 0x08

    ~Memory_1414A8B40()
    {
        if (pMemory && nKind == 1)
            (*sub_00000001414A7E10())->Reset(pMemory);
    }
};
struct Member_1414A8B40
{
    void* p;

    ~Member_1414A8B40() { sub_00000001414A83A0(this); }
};
struct Owner_1414A8B40
{
    Memory_1414A8B40 tMemory;             // 0x00
    Member_1414A8B40 tMember;             // 0x10
};

// 0x00000001414A8B40
void sub_00000001414A8B40(Owner_1414A8B40* pOwner) noexcept
{
    pOwner->~Owner_1414A8B40();
}
