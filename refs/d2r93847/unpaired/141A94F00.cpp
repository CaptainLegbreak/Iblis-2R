// Returns the instance at 0x143BFAD70, creating it first (0x141A951E0) when there is none yet.

void sub_0000000141A951E0();   // 0x0000000141A951E0
extern void* g_0000000143BFAD70;   // 0x0000000143BFAD70

// 0x0000000141A94F00
void* sub_0000000141A94F00()
{
    if (!g_0000000143BFAD70)
    {
        sub_0000000141A951E0();
    }

    return g_0000000143BFAD70;
}
