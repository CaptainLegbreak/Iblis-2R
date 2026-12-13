// Frees an aligned block through the pointer stored just before it, when the block is set.
void sub_000000014157AA04(void* pBlock);   // 0x000000014157AA04
// iblis: differs the other declaration takes no parameters; this call passes its arguments in registers

// 0x0000000140BBD100
void sub_0000000140BBD100(void* pUnused, void** ppBlock)
{
    if (ppBlock)
    {
        sub_000000014157AA04(ppBlock[-1]);
    }
}
