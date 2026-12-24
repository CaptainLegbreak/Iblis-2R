// A global array's dynamic initializer (stands for the compiler's ??__E symbol, which match.py cannot mark): the
// compiler's vector constructor iterator, inlined, constructs each of the 3 360-byte elements with sub_000000014058A460, then registers the array's destructor sub_00000001415271B0 with atexit.
void sub_000000014058A460(void* pObject);   // 0x000000014058A460
// iblis: differs the verified definition is the element's constructor (this only); here it is the iterator's callback taking the element
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_00000001415271B0();   // 0x00000001415271B0
extern char g_0000000141D37940[1080];   // 0x0000000141D37940

// non-original: the compiler's `vector constructor iterator' (??_H), written out so it inlines here as in ??__E
inline void VectorConstructorIterator(void* pArray, unsigned long long nSize, unsigned long long nCount, void (*pfnCtor)(void*))
{
    while (nCount-- > 0)
    {
        pfnCtor(pArray);
        pArray = (char*)pArray + nSize;
    }
}

// 0x0000000140037820
void sub_0000000140037820()
{
    VectorConstructorIterator(g_0000000141D37940, 360, 3, sub_000000014058A460);
    atexit(sub_00000001415271B0);
}
