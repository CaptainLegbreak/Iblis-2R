// A global array's destructor registered with atexit (stands for the compiler's ??__F symbol, which match.py cannot
// mark): the compiler's vector destructor iterator, inlined, destroys the 324 8-byte elements from last to first
// with sub_000000014011F490.
void sub_000000014011F490(void* pObject);   // 0x000000014011F490
// iblis: differs the verified definition is void(char*,void*,void*,void*); here it is the iterator's callback taking the element
struct Ref_1408607F0;
extern Ref_1408607F0 g_0000000141F9E1A0;   // 0x0000000141F9E1A0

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

// 0x000000014152CBF0
void sub_000000014152CBF0()
{
    VectorDestructorIterator(&g_0000000141F9E1A0, 8, 324, sub_000000014011F490);
}
