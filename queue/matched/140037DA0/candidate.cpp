// A global array's dynamic initializer (stands for the compiler's ??__E symbol, which match.py cannot mark): the
// compiler's vector constructor iterator, inlined, constructs each of the 13 288-byte elements with sub_00000001406061C0, then registers the array's destructor sub_00000001415B5BE0 with atexit.
void sub_00000001406061C0(void* pObject);   // 0x00000001406061C0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B5BE0();   // 0x00000001415B5BE0
extern char g_0000000141E270C0[3744];   // 0x0000000141E270C0

// non-original: the compiler's `vector constructor iterator' (??_H), written out so it inlines here as in ??__E
inline void VectorConstructorIterator(void* pArray, unsigned long long nSize, unsigned long long nCount, void (*pfnCtor)(void*))
{
    while (nCount-- > 0)
    {
        pfnCtor(pArray);
        pArray = (char*)pArray + nSize;
    }
}

// 0x0000000140037DA0
void sub_0000000140037DA0()
{
    VectorConstructorIterator(g_0000000141E270C0, 288, 13, sub_00000001406061C0);
    atexit(sub_00000001415B5BE0);
}
