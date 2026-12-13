// A global array's destructor registered with atexit (stands for the compiler's ??__F symbol, which match.py cannot
// mark): the compiler's vector destructor iterator, inlined, destroys the 5120 64-byte elements from last to first
// with sub_00000001401AE0F0.
void sub_00000001401AE0F0(void* pObject);   // 0x00000001401AE0F0
extern char g_0000000141E5ADB0[327680];   // 0x0000000141E5ADB0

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

// 0x00000001415D4530
void sub_00000001415D4530()
{
    VectorDestructorIterator(g_0000000141E5ADB0, 64, 5120, sub_00000001401AE0F0);
}
