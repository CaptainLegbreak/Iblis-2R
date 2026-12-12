// A global array's dynamic initializer (stands for the compiler's ??__E symbol, which match.py cannot mark): the
// compiler's vector constructor iterator, inlined, constructs each of the 4 168-byte elements with sub_00000001407B7370, then registers the array's destructor sub_00000001415B97A0 with atexit.
void sub_00000001407B7370(void* pObject);   // 0x00000001407B7370
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B97A0();   // 0x00000001415B97A0
extern char g_0000000141E29C80[672];   // 0x0000000141E29C80

// non-original: the compiler's `vector constructor iterator' (??_H), written out so it inlines here as in ??__E
inline void VectorConstructorIterator(void* pArray, unsigned long long nSize, unsigned long long nCount, void (*pfnCtor)(void*))
{
    while (nCount-- > 0)
    {
        pfnCtor(pArray);
        pArray = (char*)pArray + nSize;
    }
}

// 0x000000014003ED80
void sub_000000014003ED80()
{
    VectorConstructorIterator(g_0000000141E29C80, 168, 4, sub_00000001407B7370);
    atexit(sub_00000001415B97A0);
}
