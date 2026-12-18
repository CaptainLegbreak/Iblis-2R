// 0x0000000140351BF0  memory free
// Frees a block through the Fog allocator (0x140A20BB0, then 0x140A20C80's Free); null is ignored. The shape of
// the verified D2_FreeMemory helper (queue/matched, INVENTORY_FreeInventory).

struct D2AllocatorStrc
{
    virtual void Fn00();
    virtual void Fn08();
    virtual void Fn10();
    virtual void Fn18();
    virtual void Free(void* pMemory);
};

void sub_0000000140A20BB0();                    // 0x0000000140A20BB0
D2AllocatorStrc* sub_0000000140A20C80();        // 0x0000000140A20C80

// 0x0000000140351BF0
void sub_0000000140351BF0(void* pMemory)
{
    sub_0000000140A20BB0();
    if (pMemory)
        sub_0000000140A20C80()->Free(pMemory);
}
