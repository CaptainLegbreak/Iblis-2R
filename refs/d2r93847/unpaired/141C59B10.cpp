// Returns the instance at 0x143BFDA78, creating it first (0x141C5A010) when there is none yet.

void sub_0000000141C5A010();   // 0x0000000141C5A010
extern void* g_0000000143BFDA78;   // 0x0000000143BFDA78

// 0x0000000141C59B10
void* sub_0000000141C59B10()
{
    if (!g_0000000143BFDA78)
    {
        sub_0000000141C5A010();
    }

    return g_0000000143BFDA78;
}
