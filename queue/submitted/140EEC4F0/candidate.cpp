typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Owner_140EEC4F0
{
    char pad00[0x88];               // 0x00
    void* pBuffer;                  // 0x88
    bool bOwnsBuffer;               // 0x90
};

// 0x0000000140EEC4F0
// Frees the buffer through the installed free hook, or the default free, when the object owns it, then forgets it.
void sub_0000000140EEC4F0(Owner_140EEC4F0* pOwner)
{
    if (pOwner->bOwnsBuffer)
    {
        if (pOwner->pBuffer)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pOwner->pBuffer, 0);
            else
                sub_00000001407E3030(pOwner->pBuffer, 0);
        }
    }
    pOwner->pBuffer = 0;
    pOwner->bOwnsBuffer = false;
}
