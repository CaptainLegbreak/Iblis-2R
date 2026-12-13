// A global array's destructor registered with atexit (stands for the compiler's ??__F symbol, which match.py cannot
// mark): the compiler's vector destructor iterator, inlined, destroys the 4 160-byte elements from last to first
// with sub_00000001400881D0.
void sub_00000001400881D0(void* pObject);   // 0x00000001400881D0
extern char g_0000000141E11690[640];   // 0x0000000141E11690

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

// 0x00000001415AD970
void sub_00000001415AD970()
{
    VectorDestructorIterator(g_0000000141E11690, 160, 4, sub_00000001400881D0);
}
