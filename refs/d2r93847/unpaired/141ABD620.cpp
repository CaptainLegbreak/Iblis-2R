// Returns the instance at 0x143BFAFD8, creating it first (0x141ABD650) when there is none yet.

void sub_0000000141ABD650();   // 0x0000000141ABD650
extern void* g_0000000143BFAFD8;   // 0x0000000143BFAFD8

// 0x0000000141ABD620
void* sub_0000000141ABD620()
{
    if (!g_0000000143BFAFD8)
    {
        sub_0000000141ABD650();
    }

    return g_0000000143BFAFD8;
}
