typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx
struct Buffers_140775A90
{
    void* pFirst;   // 0x00
    void* pSecond;   // 0x08
};
void sub_0000000140775EE0(Buffers_140775A90* pBuffers);   // 0x0000000140775EE0
inline void FreeBlock_140775A90(void*& pBlock)
{
    if (pBlock)
    {
        if (g_0000000141CF8068)
            g_0000000141CF8068(pBlock, 0);
        else
            sub_0000000140771F10(pBlock, 0);
        pBlock = nullptr;
    }
}
// 0x0000000140775A90
void sub_0000000140775A90(Buffers_140775A90* pBuffers)
{
    sub_0000000140775EE0(pBuffers);
    FreeBlock_140775A90(pBuffers->pFirst);
    FreeBlock_140775A90(pBuffers->pSecond);
}
