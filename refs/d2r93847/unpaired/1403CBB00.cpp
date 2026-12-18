// Frees a block through the game allocator when it is set (the null test comes before the allocator's guard).

struct D2AllocatorStrc
{
    virtual void Fn00();
    virtual void Fn08();
    virtual void Fn10();
    virtual void Fn18();
    virtual void Free(void* pMemory);
};

void sub_0000000140A20BB0();   // 0x0000000140A20BB0
D2AllocatorStrc* sub_0000000140A20C80();   // 0x0000000140A20C80

// 0x00000001403CBB00
void sub_00000001403CBB00(void* pMemory)
{
    if (pMemory)
    {
        sub_0000000140A20BB0();
        sub_0000000140A20C80()->Free(pMemory);
    }
}
