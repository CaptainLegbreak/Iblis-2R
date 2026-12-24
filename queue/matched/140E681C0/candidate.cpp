typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Owner_140E681C0
{
    char pad00[0x88];               // 0x00
    void* pBuffer;                  // 0x88
    bool bOwnsBuffer;               // 0x90
};

// 0x0000000140E681C0
// Frees the buffer through the installed free hook, or the default free, when the object owns it, then forgets it.
void sub_0000000140E681C0(Owner_140E681C0* pOwner)
{
    if (pOwner->bOwnsBuffer)
    {
        if (pOwner->pBuffer)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pOwner->pBuffer, 0);
            else
                sub_0000000140771F10(pOwner->pBuffer, 0);
        }
    }
    pOwner->pBuffer = 0;
    pOwner->bOwnsBuffer = false;
}
