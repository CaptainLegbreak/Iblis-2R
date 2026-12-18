// Returns the instance at 0x143BFAD78, creating it first (0x141A951E0) when there is none yet.

void sub_0000000141A951E0();   // 0x0000000141A951E0
extern void* g_0000000143BFAD78;   // 0x0000000143BFAD78

// 0x0000000141A94F30
void* sub_0000000141A94F30()
{
    if (!g_0000000143BFAD78)
    {
        sub_0000000141A951E0();
    }

    return g_0000000143BFAD78;
}
