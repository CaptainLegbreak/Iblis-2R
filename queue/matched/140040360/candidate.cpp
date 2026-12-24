// A global array's dynamic initializer (stands for the compiler's ??__E symbol, which match.py cannot mark): the
// compiler's vector constructor iterator, inlined, constructs each of the 324 8-byte elements with sub_0000000140772850, then registers the array's destructor sub_000000014152CBF0 with atexit.
void sub_0000000140772850(void* pObject);   // 0x0000000140772850
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152CBF0();   // 0x000000014152CBF0
struct Ref_1408607F0;
extern Ref_1408607F0 g_0000000141F9E1A0;   // 0x0000000141F9E1A0

// non-original: the compiler's `vector constructor iterator' (??_H), written out so it inlines here as in ??__E
inline void VectorConstructorIterator(void* pArray, unsigned long long nSize, unsigned long long nCount, void (*pfnCtor)(void*))
{
    while (nCount-- > 0)
    {
        pfnCtor(pArray);
        pArray = (char*)pArray + nSize;
    }
}

// 0x0000000140040360
void sub_0000000140040360()
{
    VectorConstructorIterator(&g_0000000141F9E1A0, 8, 324, sub_0000000140772850);
    atexit(sub_000000014152CBF0);
}
