// A global array's destructor registered with atexit (stands for the compiler's ??__F symbol, which match.py cannot
// mark): the compiler's vector destructor iterator, inlined, destroys the 8 24-byte elements from last to first
// with sub_0000000140133A00.
void sub_0000000140133A00(void* pObject);   // 0x0000000140133A00
// iblis: differs the verified definition takes the element and three unused arguments; here it is the iterator's callback taking the element
extern char g_00000001418FACC0[192];   // 0x00000001418FACC0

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

// 0x0000000141522220
void sub_0000000141522220()
{
    VectorDestructorIterator(g_00000001418FACC0, 24, 8, sub_0000000140133A00);
}
