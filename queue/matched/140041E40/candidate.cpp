// A global array's dynamic initializer (stands for the compiler's ??__E symbol, which match.py cannot mark): the
// compiler's vector constructor iterator, inlined, constructs each of the 9 8-byte elements with sub_00000001407E3970, then registers the array's destructor sub_00000001415BC2B0 with atexit.
void sub_00000001407E3970(void* pObject);   // 0x00000001407E3970
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415BC2B0();   // 0x00000001415BC2B0
extern char g_0000000141E4F660[72];   // 0x0000000141E4F660

// non-original: the compiler's `vector constructor iterator' (??_H), written out so it inlines here as in ??__E
inline void VectorConstructorIterator(void* pArray, unsigned long long nSize, unsigned long long nCount, void (*pfnCtor)(void*))
{
    while (nCount-- > 0)
    {
        pfnCtor(pArray);
        pArray = (char*)pArray + nSize;
    }
}

// 0x0000000140041E40
void sub_0000000140041E40()
{
    VectorConstructorIterator(g_0000000141E4F660, 8, 9, sub_00000001407E3970);
    atexit(sub_00000001415BC2B0);
}
