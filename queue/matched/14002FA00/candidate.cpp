// Dynamic initializer (the compiler's ??__E symbol) of a global array of 16 objects of 0x1C bytes. The compiler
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

extern Object_140122F50 g_0000000141D230B0[16];   // 0x0000000141D230B0

// 0x000000014002FA00
void sub_000000014002FA00()
{
    new (g_0000000141D230B0) Object_140122F50[16];
}
