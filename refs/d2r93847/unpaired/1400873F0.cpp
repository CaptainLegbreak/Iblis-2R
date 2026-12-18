extern int g_0000000142A23448;   // 0x0000000142A23448
extern int g_0000000142A2344C;   // 0x0000000142A2344C

// 0x00000001400873F0
void sub_00000001400873F0(void* pUnused, bool* pEnabled)
{
    int bCurrent = g_0000000142A23448;
    if (*pEnabled != (bool)bCurrent)
    {
        g_0000000142A23448 = bCurrent == 0;
        g_0000000142A2344C = 0;
    }
}
