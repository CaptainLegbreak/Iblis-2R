// Calls the function in the global pointer at 0x1418A81B8 with the pointer stored just before the block
// (the allocation header).
typedef void (*SysFree_140775150)(void* pBlock);
extern SysFree_140775150 gpfn_00000001418A81B8;   // 0x00000001418A81B8

// 0x0000000140771F10
void sub_0000000140771F10(void* pMemory, int nFlags)
{
    return gpfn_00000001418A81B8(((void**)pMemory)[-1]);
}
