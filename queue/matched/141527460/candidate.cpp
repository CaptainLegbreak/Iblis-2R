// A global array's destructor registered with atexit (stands for the compiler's ??__F symbol, which match.py cannot
// mark): the compiler's vector destructor iterator, inlined, destroys the 13 288-byte elements from last to first
// with sub_00000001405341C0.
void sub_00000001405341C0(void* pObject);   // 0x00000001405341C0
extern char g_0000000141D37E40[3744];   // 0x0000000141D37E40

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

// 0x0000000141527460
void sub_0000000141527460()
{
    VectorDestructorIterator(g_0000000141D37E40, 288, 13, sub_00000001405341C0);
}
