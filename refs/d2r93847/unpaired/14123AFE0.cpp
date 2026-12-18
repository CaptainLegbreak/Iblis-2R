// Placed right after operator new (0x14123AFD0): forwards the block to 0x141A75240 (tail call), likely the
// matching release.

void sub_0000000141A75240(void* pMemory);   // 0x0000000141A75240

// 0x000000014123AFE0
void sub_000000014123AFE0(void* pMemory)
{
    sub_0000000141A75240(pMemory);
}
