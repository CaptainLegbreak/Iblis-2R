// A global array's dynamic initializer (stands for the compiler's ??__E symbol, which match.py cannot mark): the
// compiler's vector constructor iterator, inlined, constructs each of the 3 3096-byte elements with sub_0000000140860390, then registers the array's destructor sub_000000014152CC40 with atexit.
void sub_0000000140860390(void* pObject);   // 0x0000000140860390
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152CC40();   // 0x000000014152CC40
struct FixedVector_14085D660;
extern FixedVector_14085D660 g_0000000141F9EBC0;   // 0x0000000141F9EBC0

// non-original: the compiler's `vector constructor iterator' (??_H), written out so it inlines here as in ??__E
inline void VectorConstructorIterator(void* pArray, unsigned long long nSize, unsigned long long nCount, void (*pfnCtor)(void*))
{
    while (nCount-- > 0)
    {
        pfnCtor(pArray);
        pArray = (char*)pArray + nSize;
    }
}

// 0x00000001400403D0
void sub_00000001400403D0()
{
    VectorConstructorIterator(&g_0000000141F9EBC0, 3096, 3, sub_0000000140860390);
    atexit(sub_000000014152CC40);
}
