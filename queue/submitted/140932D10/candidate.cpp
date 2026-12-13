typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Owner_140932D10
{
    char pad00[0xe8];               // 0x00
    void* pBuffer;                  // 0xE8
    bool bOwnsBuffer;               // 0xF0
};

// 0x0000000140932D10
// Frees the buffer through the installed free hook, or the default free, when the object owns it, then forgets it.
void sub_0000000140932D10(Owner_140932D10* pOwner)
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
