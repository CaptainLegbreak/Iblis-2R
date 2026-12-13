// A global array's destructor registered with atexit (stands for the compiler's ??__F symbol, which match.py cannot
// mark): the compiler's vector destructor iterator, inlined, destroys the 8 24-byte elements from last to first
// with sub_000000014015EE80.
void sub_000000014015EE80(void* pObject);   // 0x000000014015EE80
// iblis: differs the verified definition takes the element and three unused arguments; here it is the iterator's callback taking the element
extern char g_00000001419E9D30[192];   // 0x00000001419E9D30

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

// 0x00000001415B09A0
void sub_00000001415B09A0()
{
    VectorDestructorIterator(g_00000001419E9D30, 24, 8, sub_000000014015EE80);
}
