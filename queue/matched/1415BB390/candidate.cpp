// A global array's destructor registered with atexit (stands for the compiler's ??__F symbol, which match.py cannot
// mark): the compiler's vector destructor iterator, inlined, destroys the 324 8-byte elements from last to first
// with sub_0000000140144890.
void sub_0000000140144890(void* pObject);   // 0x0000000140144890
// iblis: differs the verified definition is void(char*,void*,void*,void*); here it is the iterator's callback taking the element
struct Ref_1408D1CF0;
extern Ref_1408D1CF0 g_000000014208D7B0;   // 0x000000014208D7B0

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

// 0x00000001415BB390
void sub_00000001415BB390()
{
    VectorDestructorIterator(&g_000000014208D7B0, 8, 324, sub_0000000140144890);
}
