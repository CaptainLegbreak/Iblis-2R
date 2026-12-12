// Calls the function in the global pointer at 0x1419972F8 with the pointer stored just before the block
// (the allocation header).
typedef void (*sub_00000001407E3030_Callback)(void* pBlock);
extern sub_00000001407E3030_Callback gpfn_00000001419972F8;   // 0x00000001419972F8

// 0x00000001407E3030
void sub_00000001407E3030(void** ppBlock)
{
    return gpfn_00000001419972F8(ppBlock[-1]);
}
