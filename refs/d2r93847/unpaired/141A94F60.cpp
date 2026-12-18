// Returns the instance at 0x143BFAD60, creating it first (0x141A951E0) when there is none yet.

void sub_0000000141A951E0();   // 0x0000000141A951E0
extern void* g_0000000143BFAD60;   // 0x0000000143BFAD60

// 0x0000000141A94F60
void* sub_0000000141A94F60()
{
    if (!g_0000000143BFAD60)
    {
        sub_0000000141A951E0();
    }

    return g_0000000143BFAD60;
}
