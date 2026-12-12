// Caches the address of the found entry's payload (+0x20), or null when there is none.
void* sub_0000000140ACF530(int* pnIndex);   // 0x0000000140ACF530
extern char* g_0000000141E15608;   // 0x0000000141E15608

// 0x0000000140034220
void sub_0000000140034220()
{
    int nIndex = 0;
    char* pEntry = (char*)sub_0000000140ACF530(&nIndex);
    if (pEntry)
        g_0000000141E15608 = pEntry + 0x20;
    else
        g_0000000141E15608 = nullptr;
}
