// A global array's dynamic initializer (stands for the compiler's ??__E symbol, which match.py cannot mark): the
// compiler's vector constructor iterator, inlined, constructs each of the 8 48-byte elements with sub_000000014074FFC0, then registers the array's destructor sub_000000014152B360 with atexit.
void sub_000000014074FFC0(void* pObject);   // 0x000000014074FFC0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152B360();   // 0x000000014152B360
extern char g_0000000141D3ACC0[384];   // 0x0000000141D3ACC0

// non-original: the compiler's `vector constructor iterator' (??_H), written out so it inlines here as in ??__E
inline void VectorConstructorIterator(void* pArray, unsigned long long nSize, unsigned long long nCount, void (*pfnCtor)(void*))
{
    while (nCount-- > 0)
    {
        pfnCtor(pArray);
        pArray = (char*)pArray + nSize;
    }
}

// 0x000000014003EDB0
void sub_000000014003EDB0()
{
    VectorConstructorIterator(g_0000000141D3ACC0, 48, 7, sub_000000014074FFC0);
    atexit(sub_000000014152B360);
}
