// A global pool's dynamic initializer (stands for the compiler's ??__E symbol, which match.py cannot mark): constructs
// the 32 32-byte entries with sub_0000000140999CF0 (the compiler's vector constructor iterator, inlined), then points
// the pool's first-entry pointer at them.
void sub_0000000140999CF0(void* pObject);   // 0x0000000140999CF0

struct sub_0000000140043530_Pool
{
    char* pFirst;                           // 0x000
    char aEntries[32][32];                  // 0x008
};

extern sub_0000000140043530_Pool g_0000000141E50EE0;   // 0x0000000141E50EE0

// non-original: the compiler's `vector constructor iterator' (??_H), written out so it inlines here as in ??__E
inline void VectorConstructorIterator(void* pArray, unsigned long long nSize, unsigned long long nCount, void (*pfnCtor)(void*))
{
    while (nCount-- > 0)
    {
        pfnCtor(pArray);
        pArray = (char*)pArray + nSize;
    }
}

// 0x0000000140043530
void sub_0000000140043530()
{
    VectorConstructorIterator(g_0000000141E50EE0.aEntries, 32, 32, sub_0000000140999CF0);
    g_0000000141E50EE0.pFirst = g_0000000141E50EE0.aEntries[0];
}
