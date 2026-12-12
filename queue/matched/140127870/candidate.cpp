// With a null second argument, clears three global counters and returns 1; otherwise returns 0.
extern int g_0000000141ED9FF4;   // 0x0000000141ED9FF4
extern int g_0000000141EDA440;   // 0x0000000141EDA440
extern int g_0000000141EDA028;   // 0x0000000141EDA028

// 0x0000000140127870
int sub_0000000140127870(void* pUnused, void* pValue)
{
    if (pValue)
    {
        return 0;
    }
    g_0000000141ED9FF4 = 0;
    g_0000000141EDA440 = 0;
    g_0000000141EDA028 = 0;
    return 1;
}
