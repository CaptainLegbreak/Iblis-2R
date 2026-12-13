typedef void (*Free_0000000140808FE0)(void* pMemory, int nFlags);
extern Free_0000000140808FE0 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx
struct Buffers_1407E6BB0
{
    void* pFirst;   // 0x00
    void* pSecond;   // 0x08
};
void sub_00000001407E7000(Buffers_1407E6BB0* pBuffers);   // 0x00000001407E7000
inline void FreeBlock_1407E6BB0(void*& pBlock)
{
    if (pBlock)
    {
        if (g_0000000141DE7278)
            g_0000000141DE7278(pBlock, 0);
        else
            sub_00000001407E3030(pBlock, 0);
        pBlock = nullptr;
    }
}
// 0x00000001407E6BB0
void sub_00000001407E6BB0(Buffers_1407E6BB0* pBuffers)
{
    sub_00000001407E7000(pBuffers);
    FreeBlock_1407E6BB0(pBuffers->pFirst);
    FreeBlock_1407E6BB0(pBuffers->pSecond);
}
