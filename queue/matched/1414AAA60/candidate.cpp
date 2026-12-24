typedef void (*GuardCheck_000000014154F220)(void*);
extern GuardCheck_000000014154F220 g_000000014154F220;   // 0x000000014154F220

typedef int (*Entry_1414AAA60)(int nValue, void* pFirst, void* pSecond);
extern Entry_1414AAA60 g_0000000141C4B878;   // 0x0000000141C4B878

// 0x00000001414AAA60
int sub_00000001414AAA60(int nValue, void* pFirst, void* pSecond)
{
    Entry_1414AAA60 pEntry = g_0000000141C4B878;
    if (!pEntry)
    {
        return 0xBAD00007;
    }
    g_000000014154F220((void*)pEntry);
    return pEntry(nValue, pFirst, pSecond);
}
