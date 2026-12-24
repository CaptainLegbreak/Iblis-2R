// A global array's dynamic initializer (stands for the compiler's ??__E symbol, which match.py cannot mark): the
// compiler's vector constructor iterator, inlined, constructs each of the 5 616-byte elements with Object_1407EE900, then registers the array's destructor sub_000000014152E060 with atexit.
void Object_1407EE900(void* pObject);   // 0x00000001407EE900
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152E060();   // 0x000000014152E060
extern char g_0000000141D60640[3080];   // 0x0000000141D60640

// non-original: the compiler's `vector constructor iterator' (??_H), written out so it inlines here as in ??__E
inline void VectorConstructorIterator(void* pArray, unsigned long long nSize, unsigned long long nCount, void (*pfnCtor)(void*))
{
    while (nCount-- > 0)
    {
        pfnCtor(pArray);
        pArray = (char*)pArray + nSize;
    }
}

// 0x0000000140042580
void sub_0000000140042580()
{
    VectorConstructorIterator(g_0000000141D60640, 616, 5, Object_1407EE900);
    atexit(sub_000000014152E060);
}
