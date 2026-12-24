// A global array's destructor registered with atexit (stands for the compiler's ??__F symbol, which match.py cannot
// mark): the compiler's vector destructor iterator, inlined, destroys the 7 24-byte elements from last to first
// with sub_00000001400E8170.
void sub_00000001400E8170(void* pObject);   // 0x00000001400E8170
// iblis: differs the vector destructor iterator takes the helper's address as a function of the element pointer, so it is declared on void*
extern char g_000000014252B060[168];   // 0x000000014252B060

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

// 0x0000000141546D80
void sub_0000000141546D80()
{
    VectorDestructorIterator(g_000000014252B060, 24, 7, sub_00000001400E8170);
}
