// A global array's dynamic initializer (stands for the compiler's ??__E symbol, which match.py cannot mark): the
// compiler's vector constructor iterator, inlined, constructs each of the 5 24-byte elements with List_14029F9B0, then registers the array's destructor sub_0000000141524C80 with atexit.
void List_14029F9B0(void* pObject);   // 0x000000014029F9B0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141524C80();   // 0x0000000141524C80
extern char g_0000000141D26310[120];   // 0x0000000141D26310

// non-original: the compiler's `vector constructor iterator' (??_H), written out so it inlines here as in ??__E
inline void VectorConstructorIterator(void* pArray, unsigned long long nSize, unsigned long long nCount, void (*pfnCtor)(void*))
{
    while (nCount-- > 0)
    {
        pfnCtor(pArray);
        pArray = (char*)pArray + nSize;
    }
}

// 0x0000000140033FE0
void sub_0000000140033FE0()
{
    VectorConstructorIterator(g_0000000141D26310, 24, 5, List_14029F9B0);
    atexit(sub_0000000141524C80);
}
