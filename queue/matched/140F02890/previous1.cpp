typedef void (*Free_0000000140F02890)(void* pMemory, int nFlags);
extern Free_0000000140F02890 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called with the free hook's (pointer, flags) arguments, which every hooked-free caller passes

struct Owner_0000000140F02890
{
    char aPad[0x90];
    void* pBuffer;
};

// 0x0000000140F02890
void sub_0000000140F02890(Owner_0000000140F02890* pOwner)
{
    if (pOwner->pBuffer)
    {
        if (g_0000000141DE7278)
            g_0000000141DE7278(pOwner->pBuffer, 0);
        else
            sub_00000001407E3030(pOwner->pBuffer, 0);
        pOwner->pBuffer = nullptr;
    }
}
