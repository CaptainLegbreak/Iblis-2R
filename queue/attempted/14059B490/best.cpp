extern int g_0000000141F6C978;   // 0x0000000141F6C978
extern int g_0000000141F6EB00;   // 0x0000000141F6EB00
extern int g_0000000141F6DACC;   // 0x0000000141F6DACC
extern "C" void _Init_thread_header(int* pOnce);
extern "C" void _Init_thread_footer(int* pOnce);
extern "C" unsigned __int64 __readgsqword(unsigned long nOffset);

// non-original: the magic static written out, with TLS slot 0 read directly (the linker resolved _tls_index to 0)
// 0x000000014059B490
int sub_000000014059B490()
{
    if (g_0000000141F6EB00 > *(int*)(*(char**)__readgsqword(0x58) + 0x18))
    {
        _Init_thread_header(&g_0000000141F6EB00);
        if (g_0000000141F6EB00 == -1)
        {
            g_0000000141F6DACC = g_0000000141F6C978++;
            _Init_thread_footer(&g_0000000141F6EB00);
        }
    }
    return g_0000000141F6DACC;
}
