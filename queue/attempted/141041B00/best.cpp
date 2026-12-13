extern void* g_0000000141EBBCD0;   // 0x0000000141EBBCD0
extern unsigned int g_0000000141EBBCD8;   // 0x0000000141EBBCD8
extern unsigned int g_0000000141EBBCDC;   // 0x0000000141EBBCDC
bool sub_0000000141041C90(void* pContext, unsigned int nSize);   // 0x0000000141041C90

// Makes sure the table at g_141EBBCD0 holds 0x81 entries (growing it through 0x141041C90 when it is smaller), then
// sets the count to 0x81 and clears every entry.
// 0x0000000141041B00
bool sub_0000000141041B00(void* pContext)
{
    if (g_0000000141EBBCD8 <= 0x80)
    {
        unsigned int nSize;
        if (g_0000000141EBBCDC == 0)
            nSize = 0x81;
        else if (g_0000000141EBBCDC < 0x81)
            nSize = 0xC9;
        else
            goto clear;
        if (!sub_0000000141041C90(pContext, nSize))
            return false;
    }
clear:
    g_0000000141EBBCD8 = 0x81;
    for (unsigned int i = 0; i < g_0000000141EBBCD8; ++i)
        ((unsigned long long*)g_0000000141EBBCD0)[i] = 0;
    return true;
}
