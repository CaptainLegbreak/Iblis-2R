// A global array's dynamic initializer (stands for the compiler's ??__E symbol, which match.py cannot mark): the
// compiler's vector constructor iterator, inlined, constructs each of the 324 32-byte elements with sub_000000014085B990, then registers the array's destructor sub_000000014152CB30 with atexit.
void sub_000000014085B990(void* pObject);   // 0x000000014085B990
int atexit(void (__cdecl* pFunc)(void));   // 0x00000001414DFAEC
void sub_000000014152CB30();   // 0x000000014152CB30
struct Cell_14085FC90;
extern Cell_14085FC90 g_0000000141D5CCB0;   // 0x0000000141D5CCB0

// non-original: the compiler's `vector constructor iterator' (??_H), written out so it inlines here as in ??__E
inline void VectorConstructorIterator(void* pArray, unsigned long long nSize, unsigned long long nCount, void (*pfnCtor)(void*))
{
    while (nCount-- > 0)
    {
        pfnCtor(pArray);
        pArray = (char*)pArray + nSize;
    }
}

// 0x0000000140040300
void sub_0000000140040300()
{
    VectorConstructorIterator(&g_0000000141D5CCB0, 32, 324, sub_000000014085B990);
    atexit(sub_000000014152CB30);
}
