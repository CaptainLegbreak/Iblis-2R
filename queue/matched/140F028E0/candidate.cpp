typedef void (*Free_0000000140F028E0)(void* pMemory, int nFlags);
extern Free_0000000140F028E0 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the fallback is called with the same two arguments as the hook (edx is zeroed before the branch), as in three verified callers

struct sub_0000000140F028E0_Object
{
    char pad0x00[0x70];
    void* pBuffer;                          // 0x70
};

// 0x0000000140F028E0
void sub_0000000140F028E0(sub_0000000140F028E0_Object* pThis)
{
    if (pThis->pBuffer != nullptr)
    {
        if (g_0000000141DE7278)
            g_0000000141DE7278(pThis->pBuffer, 0);
        else
            sub_00000001407E3030(pThis->pBuffer, 0);
        pThis->pBuffer = nullptr;
    }
}
