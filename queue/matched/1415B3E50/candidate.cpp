// A global array's destructor registered with atexit (stands for the compiler's ??__F symbol, which match.py cannot
// mark): the compiler's vector destructor iterator, inlined, destroys the 21 32-byte elements from last to first
// with sub_00000001404D7430.
void sub_00000001404D7430(void* pObject);   // 0x00000001404D7430
// iblis: differs the verified definition is the element's destructor (this only); here it is the iterator's callback taking the element
extern char g_0000000141E15950[672];   // 0x0000000141E15950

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

// 0x00000001415B3E50
void sub_00000001415B3E50()
{
    VectorDestructorIterator(g_0000000141E15950, 32, 21, sub_00000001404D7430);
}
