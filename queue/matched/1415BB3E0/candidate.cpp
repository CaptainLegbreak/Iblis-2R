// A global array's destructor registered with atexit (stands for the compiler's ??__F symbol, which match.py cannot
// mark): the compiler's vector destructor iterator, inlined, destroys the 3 3096-byte elements from last to first
// with sub_00000001408CF010.
void sub_00000001408CF010(void* pObject);   // 0x00000001408CF010
// iblis: differs the verified definition is void(); here it is the iterator's callback taking the element
struct FixedVector_1408CEB60;
extern FixedVector_1408CEB60 g_000000014208E1D0;   // 0x000000014208E1D0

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

// 0x00000001415BB3E0
void sub_00000001415BB3E0()
{
    VectorDestructorIterator(&g_000000014208E1D0, 3096, 3, sub_00000001408CF010);
}
