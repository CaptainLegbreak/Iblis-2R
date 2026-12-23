// Calls the function in the global pointer at 0x1419972F8 with the pointer stored just before the block
// (the allocation header).
typedef void (*SysFree_1407E6270)(void* pBlock);
extern SysFree_1407E6270 gpfn_00000001419972F8;   // 0x00000001419972F8

// 0x00000001407E3030
void sub_00000001407E3030(void* pMemory, int nFlags)
{
    return gpfn_00000001419972F8(((void**)pMemory)[-1]);
}
