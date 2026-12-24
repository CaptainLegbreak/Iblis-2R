// A global array's dynamic initializer (stands for the compiler's ??__E symbol, which match.py cannot mark): the
// compiler's vector constructor iterator, inlined, constructs each of the 250 32-byte elements with sub_00000001401405B0, then registers the array's destructor sub_0000000141522540 with atexit.
void sub_00000001401405B0(void* pObject);   // 0x00000001401405B0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_0000000141522540();   // 0x0000000141522540
extern char g_0000000141D23640[8000];   // 0x0000000141D23640

// non-original: the compiler's `vector constructor iterator' (??_H), written out so it inlines here as in ??__E
inline void VectorConstructorIterator(void* pArray, unsigned long long nSize, unsigned long long nCount, void (*pfnCtor)(void*))
{
    while (nCount-- > 0)
    {
        pfnCtor(pArray);
        pArray = (char*)pArray + nSize;
    }
}

// 0x000000014002FEE0
void sub_000000014002FEE0()
{
    VectorConstructorIterator(g_0000000141D23640, 32, 250, sub_00000001401405B0);
    atexit(sub_0000000141522540);
}
