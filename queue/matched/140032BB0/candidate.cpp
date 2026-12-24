// A global array's dynamic initializer (stands for the compiler's ??__E symbol, which match.py cannot mark): the
// compiler's vector constructor iterator, inlined, constructs each of the 12 32-byte elements with sub_0000000140170780, then registers the array's destructor sub_00000001415230F0 with atexit.
void sub_0000000140170780(void* pObject);   // 0x0000000140170780
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001415230F0();   // 0x00000001415230F0
extern char g_0000000141D25790[384];   // 0x0000000141D25790

// non-original: the compiler's `vector constructor iterator' (??_H), written out so it inlines here as in ??__E
inline void VectorConstructorIterator(void* pArray, unsigned long long nSize, unsigned long long nCount, void (*pfnCtor)(void*))
{
    while (nCount-- > 0)
    {
        pfnCtor(pArray);
        pArray = (char*)pArray + nSize;
    }
}

// 0x0000000140032BB0
void sub_0000000140032BB0()
{
    VectorConstructorIterator(g_0000000141D25790, 32, 12, sub_0000000140170780);
    atexit(sub_00000001415230F0);
}
