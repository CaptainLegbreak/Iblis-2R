// A global array's destructor registered with atexit (stands for the compiler's ??__F symbol, which match.py cannot
// mark): the compiler's vector destructor iterator, inlined, destroys the 3 3096-byte elements from last to first
// with sub_000000014085DB10.
void sub_000000014085DB10(void* pObject);   // 0x000000014085DB10
// iblis: differs the verified definition is void(); here it is the iterator's callback taking the element
struct FixedVector_14085D660;
extern FixedVector_14085D660 g_0000000141F9EBC0;   // 0x0000000141F9EBC0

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

// 0x000000014152CC40
void sub_000000014152CC40()
{
    VectorDestructorIterator(&g_0000000141F9EBC0, 3096, 3, sub_000000014085DB10);
}
