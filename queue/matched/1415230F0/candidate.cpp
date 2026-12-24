// A global array's destructor registered with atexit (stands for the compiler's ??__F symbol, which match.py cannot
// mark): the compiler's vector destructor iterator, inlined, destroys the 12 32-byte elements from last to first
// with sub_00000001401707A0.
void sub_00000001401707A0(void* pObject);   // 0x00000001401707A0
extern char g_0000000141D25790[384];   // 0x0000000141D25790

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

// 0x00000001415230F0
void sub_00000001415230F0()
{
    VectorDestructorIterator(g_0000000141D25790, 32, 12, sub_00000001401707A0);
}
