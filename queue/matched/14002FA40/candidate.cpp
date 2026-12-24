// Dynamic initializer (the compiler's ??__E symbol) of a global array of 32 objects of 0x1C bytes. The compiler
// constructs such an array with its inlined vector constructor iterator, written here as an array placement new.

struct Object_140122F50
{
    Object_140122F50();   // 0x0000000140122F50

    char aData[0x1C];
};

inline void* operator new[](unsigned long long nSize, void* pWhere)
{
    return pWhere;
}

extern Object_140122F50 g_0000000141D23270[32];   // 0x0000000141D23270

// 0x000000014002FA40
void sub_000000014002FA40()
{
    new (g_0000000141D23270) Object_140122F50[32];
}
