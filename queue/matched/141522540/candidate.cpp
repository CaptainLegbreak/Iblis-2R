// A global array's destructor registered with atexit (stands for the compiler's ??__F symbol, which match.py cannot
// mark): the compiler's vector destructor iterator, inlined, destroys the 250 32-byte elements from last to first
// with sub_0000000140140100.
void sub_0000000140140100(void* pObject);   // 0x0000000140140100
// iblis: differs the vector destructor iterator takes the helper's address as a function of the element pointer, so it is declared on void*
extern char g_0000000141D23640[8000];   // 0x0000000141D23640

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

// 0x0000000141522540
void sub_0000000141522540()
{
    VectorDestructorIterator(g_0000000141D23640, 32, 250, sub_0000000140140100);
}
