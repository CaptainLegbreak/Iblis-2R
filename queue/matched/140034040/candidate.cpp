// Caches the address of the found entry's payload (+0x20), or null when there is none.
void* sub_0000000140A557A0(int* pnIndex);   // 0x0000000140A557A0
extern char* g_0000000141D26388;   // 0x0000000141D26388

// 0x0000000140034040
void sub_0000000140034040()
{
    int nIndex = 0;
    char* pEntry = (char*)sub_0000000140A557A0(&nIndex);
    if (pEntry)
        g_0000000141D26388 = pEntry + 0x20;
    else
        g_0000000141D26388 = nullptr;
}
