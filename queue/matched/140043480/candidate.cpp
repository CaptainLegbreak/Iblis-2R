// A global pool's dynamic initializer (stands for the compiler's ??__E symbol, which match.py cannot mark): constructs
// the 32 32-byte entries with sub_00000001409270B0 (the compiler's vector constructor iterator, inlined), then points
// the pool's first-entry pointer at them.
void sub_00000001409270B0(void* pObject);   // 0x00000001409270B0

struct sub_0000000140043480_Pool
{
    char* pFirst;                           // 0x000
    char aEntries[32][32];                  // 0x008
};

extern sub_0000000140043480_Pool g_0000000141D61C30;   // 0x0000000141D61C30

// non-original: the compiler's `vector constructor iterator' (??_H), written out so it inlines here as in ??__E
inline void VectorConstructorIterator(void* pArray, unsigned long long nSize, unsigned long long nCount, void (*pfnCtor)(void*))
{
    while (nCount-- > 0)
    {
        pfnCtor(pArray);
        pArray = (char*)pArray + nSize;
    }
}

// 0x0000000140043480
void sub_0000000140043480()
{
    VectorConstructorIterator(g_0000000141D61C30.aEntries, 32, 32, sub_00000001409270B0);
    g_0000000141D61C30.pFirst = g_0000000141D61C30.aEntries[0];
}
