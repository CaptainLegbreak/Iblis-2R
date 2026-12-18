// Forwards its first, third and fourth arguments to 0x141190040 and reports success.

void sub_0000000141190040(void* pArg0, void* pArg2, int nArg3);   // 0x0000000141190040

// 0x000000014118FDE0
bool sub_000000014118FDE0(void* pArg0, void* pArg1, void* pArg2, int nArg3)
{
    sub_0000000141190040(pArg0, pArg2, nArg3);
    return true;
}
