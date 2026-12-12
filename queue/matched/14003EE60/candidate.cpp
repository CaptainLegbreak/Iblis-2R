// A global array's dynamic initializer (stands for the compiler's ??__E symbol, which match.py cannot mark): the
// compiler's vector constructor iterator, inlined, constructs each of the 8 48-byte elements with sub_00000001407C07F0, then registers the array's destructor sub_00000001415B9AD0 with atexit.
void sub_00000001407C07F0(void* pObject);   // 0x00000001407C07F0
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B9AD0();   // 0x00000001415B9AD0
extern char g_0000000141E29F40[384];   // 0x0000000141E29F40

// non-original: the compiler's `vector constructor iterator' (??_H), written out so it inlines here as in ??__E
inline void VectorConstructorIterator(void* pArray, unsigned long long nSize, unsigned long long nCount, void (*pfnCtor)(void*))
{
    while (nCount-- > 0)
    {
        pfnCtor(pArray);
        pArray = (char*)pArray + nSize;
    }
}

// 0x000000014003EE60
void sub_000000014003EE60()
{
    VectorConstructorIterator(g_0000000141E29F40, 48, 8, sub_00000001407C07F0);
    atexit(sub_00000001415B9AD0);
}
