// The game's free hook at 0x141DE7278, when one is set.
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030

// Frees a block through the hook, or the default way without one; nothing for a null pointer.
// 0x00000001407E3010
void sub_00000001407E3010(void* pMemory, int nFlags)
{
    if (!pMemory)
        return;
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, nFlags);
    else
        sub_00000001407E3030(pMemory, nFlags);
}
