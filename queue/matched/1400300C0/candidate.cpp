// A global array's dynamic initializer (stands for the compiler's ??__E symbol, which match.py cannot mark): the
// compiler's vector constructor iterator, inlined, constructs each of the 250 32-byte elements with sub_000000014016E810, then registers the array's destructor sub_00000001415B0CC0 with atexit.
void sub_000000014016E810(void* pObject);   // 0x000000014016E810
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B0CC0();   // 0x00000001415B0CC0
extern char g_0000000141E128C0[8000];   // 0x0000000141E128C0

// non-original: the compiler's `vector constructor iterator' (??_H), written out so it inlines here as in ??__E
inline void VectorConstructorIterator(void* pArray, unsigned long long nSize, unsigned long long nCount, void (*pfnCtor)(void*))
{
    while (nCount-- > 0)
    {
        pfnCtor(pArray);
        pArray = (char*)pArray + nSize;
    }
}

// 0x00000001400300C0
void sub_00000001400300C0()
{
    VectorConstructorIterator(g_0000000141E128C0, 32, 250, sub_000000014016E810);
    atexit(sub_00000001415B0CC0);
}
