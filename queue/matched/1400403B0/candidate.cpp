// A global array's dynamic initializer (stands for the compiler's ??__E symbol, which match.py cannot mark): the
// compiler's vector constructor iterator, inlined, constructs each of the 324 32-byte elements with sub_00000001408CCE90, then registers the array's destructor sub_00000001415BB2D0 with atexit.
void sub_00000001408CCE90(void* pObject);   // 0x00000001408CCE90
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415BB2D0();   // 0x00000001415BB2D0
struct Cell_1408D1190;
extern Cell_1408D1190 g_0000000141E4BF50;   // 0x0000000141E4BF50

// non-original: the compiler's `vector constructor iterator' (??_H), written out so it inlines here as in ??__E
inline void VectorConstructorIterator(void* pArray, unsigned long long nSize, unsigned long long nCount, void (*pfnCtor)(void*))
{
    while (nCount-- > 0)
    {
        pfnCtor(pArray);
        pArray = (char*)pArray + nSize;
    }
}

// 0x00000001400403B0
void sub_00000001400403B0()
{
    VectorConstructorIterator(&g_0000000141E4BF50, 32, 324, sub_00000001408CCE90);
    atexit(sub_00000001415BB2D0);
}
