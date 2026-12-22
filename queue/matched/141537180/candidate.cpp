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
IAllocator** sub_0000000141536450();   // 0x0000000141536450
// iblis: differs this unit's own view of the types; same registers and sizes
void sub_00000001415369E0(void* pMember) noexcept;   // 0x00000001415369E0

struct Memory_141537180
{
    void* pMemory;                          // 0x00
    int nKind;                              // 0x08

    ~Memory_141537180()
    {
        if (pMemory && nKind == 1)
            (*sub_0000000141536450())->Reset(pMemory);
    }
};
struct Member_141537180
{
    void* p;

    ~Member_141537180() { sub_00000001415369E0(this); }
};
struct Owner_141537180
{
    Memory_141537180 tMemory;             // 0x00
    Member_141537180 tMember;             // 0x10
};

// 0x0000000141537180
void sub_0000000141537180(Owner_141537180* pOwner) noexcept
{
    pOwner->~Owner_141537180();
}
