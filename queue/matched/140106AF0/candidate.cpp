// With a null second argument, clears three global counters and returns 1; otherwise returns 0.
extern int g_0000000141DEAD54;   // 0x0000000141DEAD54
extern int g_0000000141DEB1A0;   // 0x0000000141DEB1A0
extern int g_0000000141DEAD88;   // 0x0000000141DEAD88

// 0x0000000140106AF0
int sub_0000000140106AF0(void* pUnused, void* pValue)
{
    if (pValue)
    {
        return 0;
    }
    g_0000000141DEAD54 = 0;
    g_0000000141DEB1A0 = 0;
    g_0000000141DEAD88 = 0;
    return 1;
}
