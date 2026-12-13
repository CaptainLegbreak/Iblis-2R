// A global array's destructor registered with atexit (stands for the compiler's ??__F symbol, which match.py cannot
// mark): the compiler's vector destructor iterator, inlined, destroys the 4 40-byte elements from last to first
// with sub_000000014005CBF0.
void sub_000000014005CBF0(void* pObject);   // 0x000000014005CBF0
// iblis: differs the vector destructor iterator takes the helper's address as a function of the element pointer, so it is declared on void*
extern char g_0000000142620F20[160];   // 0x0000000142620F20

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

// 0x00000001415D7BD0
void sub_00000001415D7BD0()
{
    VectorDestructorIterator(g_0000000142620F20, 40, 4, sub_000000014005CBF0);
}
