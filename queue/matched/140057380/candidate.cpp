// A global array's dynamic initializer (stands for the compiler's ??__E symbol, which match.py cannot mark): the
// compiler's vector constructor iterator, inlined, constructs each of the 3 four-byte elements with
// sub_00000001405D6C70.
void sub_00000001405D6C70(void* pObject);   // 0x00000001405D6C70
// iblis: differs the vector constructor iterator takes the constructor's address, which C++ cannot name, so it is declared as a free function of its this pointer
extern int g_0000000141DCC790[3];   // 0x0000000141DCC790

// non-original: the compiler's `vector constructor iterator' (??_H), written out so it inlines here as in ??__E
inline void VectorConstructorIterator(void* pArray, unsigned long long nSize, unsigned long long nCount, void (*pfnCtor)(void*))
{
    while (nCount-- > 0)
    {
        pfnCtor(pArray);
        pArray = (char*)pArray + nSize;
    }
}

// 0x0000000140057380
void sub_0000000140057380()
{
    VectorConstructorIterator(g_0000000141DCC790, sizeof(int), 3, sub_00000001405D6C70);
}
