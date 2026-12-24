// Frees an aligned block through the pointer stored just before it, when the block is set.
void sub_00000001414E8158(void* pBlock);   // 0x00000001414E8158
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers

// 0x0000000140B430B0
void sub_0000000140B430B0(void* pUnused, void** ppBlock)
{
    if (ppBlock)
    {
        sub_00000001414E8158(ppBlock[-1]);
    }
}
