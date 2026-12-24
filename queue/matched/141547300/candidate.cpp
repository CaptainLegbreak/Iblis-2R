// A global array's destructor registered with atexit (stands for the compiler's ??__F symbol, which match.py cannot
// mark): the compiler's vector destructor iterator, inlined, destroys the 5 40-byte elements from last to first
// with sub_000000014005CC00.
void sub_000000014005CC00(void* pObject);   // 0x000000014005CC00
// iblis: differs the vector destructor iterator takes the helper's address as a function of the element pointer, so it is declared on void*
struct String_1400357E0;
extern String_1400357E0 g_0000000141DBBCA0;   // 0x0000000141DBBCA0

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

// 0x0000000141547300
void sub_0000000141547300()
{
    VectorDestructorIterator(&g_0000000141DBBCA0, 40, 5, sub_000000014005CC00);
}
