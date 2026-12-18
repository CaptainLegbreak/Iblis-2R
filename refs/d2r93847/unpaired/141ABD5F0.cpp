// Returns the instance at 0x143BFAFD0, creating it first (0x141ABD650) when there is none yet.

void sub_0000000141ABD650();   // 0x0000000141ABD650
extern void* g_0000000143BFAFD0;   // 0x0000000143BFAFD0

// 0x0000000141ABD5F0
void* sub_0000000141ABD5F0()
{
    if (!g_0000000143BFAFD0)
    {
        sub_0000000141ABD650();
    }

    return g_0000000143BFAFD0;
}
