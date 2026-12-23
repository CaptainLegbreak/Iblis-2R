// A global array's destructor registered with atexit (stands for the compiler's ??__F symbol, which match.py cannot
// mark): the compiler's vector destructor iterator, inlined, destroys the 324 32-byte elements from last to first
// with sub_00000001408CCEA0.
void sub_00000001408CCEA0(void* pObject);   // 0x00000001408CCEA0
// iblis: differs the verified definition is void(char*,void*,void*,void*); here it is the iterator's callback taking the element
struct Cell_1408D1190;
extern Cell_1408D1190 g_0000000141E4BF50;   // 0x0000000141E4BF50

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

// 0x00000001415BB2D0
void sub_00000001415BB2D0()
{
    VectorDestructorIterator(&g_0000000141E4BF50, 32, 324, sub_00000001408CCEA0);
}
