// A global array's destructor registered with atexit (stands for the compiler's ??__F symbol, which match.py cannot
// mark): the compiler's vector destructor iterator, inlined, destroys the 4 168-byte elements from last to first
// with sub_00000001407B73D0.
struct State_1407B73D0
{
    void Reset();   // 0x00000001407B73D0
};

// non-original: the helper as a function of the element pointer, the form the vector destructor iterator takes
inline void ResetElement(void* pObject)
{
    ((State_1407B73D0*)pObject)->Reset();
}
extern char g_0000000141E29C80[672];   // 0x0000000141E29C80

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

// 0x00000001415B97A0
void sub_00000001415B97A0()
{
    VectorDestructorIterator(g_0000000141E29C80, 168, 4, ResetElement);
}
