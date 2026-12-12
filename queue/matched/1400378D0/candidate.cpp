// A global array's dynamic initializer (stands for the compiler's ??__E symbol, which match.py cannot mark): the
// compiler's vector constructor iterator, inlined, constructs each of the 3 360-byte elements with sub_00000001405F9290, then registers the array's destructor sub_00000001415B5930 with atexit.
void sub_00000001405F9290(void* pObject);   // 0x00000001405F9290
// iblis: differs the verified definition is the element's constructor (this only); here it is the iterator's callback taking the element
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B5930();   // 0x00000001415B5930
extern char g_0000000141E26BC0[1080];   // 0x0000000141E26BC0

// non-original: the compiler's `vector constructor iterator' (??_H), written out so it inlines here as in ??__E
inline void VectorConstructorIterator(void* pArray, unsigned long long nSize, unsigned long long nCount, void (*pfnCtor)(void*))
{
    while (nCount-- > 0)
    {
        pfnCtor(pArray);
        pArray = (char*)pArray + nSize;
    }
}

// 0x00000001400378D0
void sub_00000001400378D0()
{
    VectorConstructorIterator(g_0000000141E26BC0, 360, 3, sub_00000001405F9290);
    atexit(sub_00000001415B5930);
}
