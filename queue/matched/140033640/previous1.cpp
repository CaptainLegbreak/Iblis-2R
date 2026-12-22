// A global array's dynamic initializer (stands for the compiler's ??__E symbol, which match.py cannot mark): the
// compiler's vector constructor iterator, inlined, constructs each of the 4 16-byte elements with sub_00000001400B0F20, then registers the array's destructor sub_00000001415B2B90 with atexit.
void sub_00000001400B0F20(void* pObject);   // 0x00000001400B0F20
int atexit(void (__cdecl* pFunc)(void));   // 0x000000014156E12C
void sub_00000001415B2B90();   // 0x00000001415B2B90
struct D2DataTablesStrc;

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40

// non-original: the compiler's `vector constructor iterator' (??_H), written out so it inlines here as in ??__E
inline void VectorConstructorIterator(void* pArray, unsigned long long nSize, unsigned long long nCount, void (*pfnCtor)(void*))
{
    while (nCount-- > 0)
    {
        pfnCtor(pArray);
        pArray = (char*)pArray + nSize;
    }
}

// 0x0000000140033640
void sub_0000000140033640()
{
    VectorConstructorIterator(g_0000000141E14C40, 16, 4, sub_00000001400B0F20);
    atexit(sub_00000001415B2B90);
}
