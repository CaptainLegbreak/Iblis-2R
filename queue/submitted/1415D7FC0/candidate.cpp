// A global array's destructor registered with atexit (stands for the compiler's ??__F symbol, which match.py cannot
// mark): the compiler's vector destructor iterator, inlined, destroys the 27 816-byte elements from last to first
// with sub_0000000140D572A0.
void sub_0000000140D572A0(void* pObject);   // 0x0000000140D572A0
extern char g_0000000141EAB310[22032];   // 0x0000000141EAB310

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

// 0x00000001415D7FC0
void sub_00000001415D7FC0()
{
    VectorDestructorIterator(g_0000000141EAB310, 816, 27, sub_0000000140D572A0);
}
