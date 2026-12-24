typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called with the free hook's (pointer, flags) arguments, which every hooked-free caller passes

struct Owner_0000000140E7E560
{
    char aPad[0x90];
    void* pBuffer;
};

// 0x0000000140E7E560
void sub_0000000140E7E560(Owner_0000000140E7E560* pOwner)
{
    if (pOwner->pBuffer)
    {
        if (g_0000000141CF8068)
            g_0000000141CF8068(pOwner->pBuffer, 0);
        else
            sub_0000000140771F10(pOwner->pBuffer, 0);
        pOwner->pBuffer = nullptr;
    }
}
