// A global array's dynamic initializer (stands for the compiler's ??__E symbol, which match.py cannot mark): the
// compiler's vector constructor iterator, inlined, constructs each of the 21 32-byte elements with sub_000000014048B420, then registers the array's destructor sub_00000001415256D0 with atexit.
void sub_000000014048B420(void* pObject);   // 0x000000014048B420
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001415256D0();   // 0x00000001415256D0
extern char g_0000000141D266D0[672];   // 0x0000000141D266D0

// non-original: the compiler's `vector constructor iterator' (??_H), written out so it inlines here as in ??__E
inline void VectorConstructorIterator(void* pArray, unsigned long long nSize, unsigned long long nCount, void (*pfnCtor)(void*))
{
    while (nCount-- > 0)
    {
        pfnCtor(pArray);
        pArray = (char*)pArray + nSize;
    }
}

// 0x0000000140034340
void sub_0000000140034340()
{
    VectorConstructorIterator(g_0000000141D266D0, 32, 21, sub_000000014048B420);
    atexit(sub_00000001415256D0);
}
