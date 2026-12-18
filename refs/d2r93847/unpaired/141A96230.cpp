// Returns the instance at 0x143BFADB8, creating it first (0x141A96290) when there is none yet.

void sub_0000000141A96290();   // 0x0000000141A96290
extern void* g_0000000143BFADB8;   // 0x0000000143BFADB8

// 0x0000000141A96230
void* sub_0000000141A96230()
{
    if (!g_0000000143BFADB8)
    {
        sub_0000000141A96290();
    }

    return g_0000000143BFADB8;
}
