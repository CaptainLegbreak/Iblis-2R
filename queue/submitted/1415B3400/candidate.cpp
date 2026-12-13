// A global array's destructor registered with atexit (stands for the compiler's ??__F symbol, which match.py cannot
// mark): the compiler's vector destructor iterator, inlined, destroys the 5 24-byte elements from last to first
// with sub_00000001402E77F0.
void sub_00000001402E77F0(void* pObject);   // 0x00000001402E77F0
// iblis: differs the vector destructor iterator takes the helper's address as a function of the element pointer, so it is declared on void*
extern char g_0000000141E15590[120];   // 0x0000000141E15590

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

// 0x00000001415B3400
void sub_00000001415B3400()
{
    VectorDestructorIterator(g_0000000141E15590, 24, 5, sub_00000001402E77F0);
}
