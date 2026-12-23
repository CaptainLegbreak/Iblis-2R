// A global array's dynamic initializer (stands for the compiler's ??__E symbol, which match.py cannot mark): the
// compiler's vector constructor iterator, inlined, constructs each of the 3 3096-byte elements with sub_00000001408D1890, then registers the array's destructor sub_00000001415BB3E0 with atexit.
void sub_00000001408D1890(void* pObject);   // 0x00000001408D1890
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415BB3E0();   // 0x00000001415BB3E0
struct FixedVector_1408CEB60;
extern FixedVector_1408CEB60 g_000000014208E1D0;   // 0x000000014208E1D0

// non-original: the compiler's `vector constructor iterator' (??_H), written out so it inlines here as in ??__E
inline void VectorConstructorIterator(void* pArray, unsigned long long nSize, unsigned long long nCount, void (*pfnCtor)(void*))
{
    while (nCount-- > 0)
    {
        pfnCtor(pArray);
        pArray = (char*)pArray + nSize;
    }
}

// 0x0000000140040480
void sub_0000000140040480()
{
    VectorConstructorIterator(&g_000000014208E1D0, 3096, 3, sub_00000001408D1890);
    atexit(sub_00000001415BB3E0);
}
