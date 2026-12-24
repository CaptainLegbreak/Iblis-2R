// A global array's destructor registered with atexit (stands for the compiler's ??__F symbol, which match.py cannot
// mark): the compiler's vector destructor iterator, inlined, destroys the 4 160-byte elements from last to first
// with sub_0000000140079380.
void sub_0000000140079380(void* pObject);   // 0x0000000140079380
extern char g_0000000141D22450[640];   // 0x0000000141D22450

// non-original: the compiler's `vector destructor iterator' (??_I), written out so it inlines here as in ??__F
inline void VectorDestructorIterator(void* pArray, unsigned long long nSize, unsigned long long nCount, void (*pfnDtor)(void*))
{
    pArray = (char*)pArray + nSize * nCount;
    while (nCount-- > 0)
    {
        pArray = (char*)pArray - nSize;
        pfnDtor(pArray);
    }
}

// 0x000000014151F280
void sub_000000014151F280()
{
    VectorDestructorIterator(g_0000000141D22450, 160, 4, sub_0000000140079380);
}
