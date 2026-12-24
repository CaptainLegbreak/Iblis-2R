// A global array's dynamic initializer (stands for the compiler's ??__E symbol, which match.py cannot mark): the
// compiler's vector constructor iterator, inlined, constructs each of the 14 40-byte elements with sub_0000000140666FA0, then registers the array's destructor sub_000000014152AC60 with atexit.
void sub_0000000140666FA0(void* pObject);   // 0x0000000140666FA0
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152AC60();   // 0x000000014152AC60
extern char g_0000000141D39DE0[560];   // 0x0000000141D39DE0

// non-original: the compiler's `vector constructor iterator' (??_H), written out so it inlines here as in ??__E
inline void VectorConstructorIterator(void* pArray, unsigned long long nSize, unsigned long long nCount, void (*pfnCtor)(void*))
{
    while (nCount-- > 0)
    {
        pfnCtor(pArray);
        pArray = (char*)pArray + nSize;
    }
}

// 0x000000014003A270
void sub_000000014003A270()
{
    VectorConstructorIterator(g_0000000141D39DE0, 40, 14, sub_0000000140666FA0);
    atexit(sub_000000014152AC60);
}
