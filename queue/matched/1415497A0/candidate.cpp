// A global array's destructor registered with atexit (stands for the compiler's ??__F symbol, which match.py cannot
// mark): the compiler's vector destructor iterator, inlined, destroys the 27 816-byte elements from last to first
// with sub_0000000140CD3040.
void sub_0000000140CD3040(void* pObject);   // 0x0000000140CD3040
extern char g_0000000141DBBF40[22032];   // 0x0000000141DBBF40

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

// 0x00000001415497A0
void sub_00000001415497A0()
{
    VectorDestructorIterator(g_0000000141DBBF40, 816, 27, sub_0000000140CD3040);
}
