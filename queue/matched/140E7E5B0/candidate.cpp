typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the fallback is called with the same two arguments as the hook (edx is zeroed before the branch), as in three verified callers

struct sub_0000000140E7E5B0_Object
{
    char pad0x00[0x70];
    void* pBuffer;                          // 0x70
};

// 0x0000000140E7E5B0
void sub_0000000140E7E5B0(sub_0000000140E7E5B0_Object* pThis)
{
    if (pThis->pBuffer != nullptr)
    {
        if (g_0000000141CF8068)
            g_0000000141CF8068(pThis->pBuffer, 0);
        else
            sub_0000000140771F10(pThis->pBuffer, 0);
        pThis->pBuffer = nullptr;
    }
}
