// A global array's destructor registered with atexit (stands for the compiler's ??__F symbol, which match.py cannot
// mark): the compiler's vector destructor iterator, inlined, destroys the 324 32-byte elements from last to first
// with sub_000000014085B9A0.
void sub_000000014085B9A0(void* pObject);   // 0x000000014085B9A0
// iblis: differs the verified definition is void(char*,void*,void*,void*); here it is the iterator's callback taking the element
struct Cell_14085FC90;
extern Cell_14085FC90 g_0000000141D5CCB0;   // 0x0000000141D5CCB0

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

// 0x000000014152CB30
void sub_000000014152CB30()
{
    VectorDestructorIterator(&g_0000000141D5CCB0, 32, 324, sub_000000014085B9A0);
}
