// MonsterMode.cpp: after 0x140A20BB0, frees the block through the allocator 0x140A20C80 gives (its virtual at
// +0x20) when there is one. Written from the disassembly.

struct D2AllocatorStrc
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03();
    virtual void Free(void* pMemory);
};

void sub_0000000140A20BB0();   // 0x0000000140A20BB0
D2AllocatorStrc* sub_0000000140A20C80();   // 0x0000000140A20C80

// 0x0000000140447380
void sub_0000000140447380(void* pUnused, void* pMemory)
{
    sub_0000000140A20BB0();
    if (pMemory)
        sub_0000000140A20C80()->Free(pMemory);
}
