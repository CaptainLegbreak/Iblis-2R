// A global array's dynamic initializer (stands for the compiler's ??__E symbol, which match.py cannot mark): the
// compiler's vector constructor iterator, inlined, constructs each of the 4 168-byte elements with sub_0000000140747660, then registers the array's destructor sub_000000014152B030 with atexit.
void sub_0000000140747660(void* pObject);   // 0x0000000140747660
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152B030();   // 0x000000014152B030
extern char g_0000000141D3AA00[672];   // 0x0000000141D3AA00

// non-original: the compiler's `vector constructor iterator' (??_H), written out so it inlines here as in ??__E
inline void VectorConstructorIterator(void* pArray, unsigned long long nSize, unsigned long long nCount, void (*pfnCtor)(void*))
{
    while (nCount-- > 0)
    {
        pfnCtor(pArray);
        pArray = (char*)pArray + nSize;
    }
}

// 0x000000014003ECD0
void sub_000000014003ECD0()
{
    VectorConstructorIterator(g_0000000141D3AA00, 168, 4, sub_0000000140747660);
    atexit(sub_000000014152B030);
}
