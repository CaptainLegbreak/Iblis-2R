// Dynamic initializer (the compiler's ??__E symbol) of a global array of 8 objects of 0x8 bytes. The compiler
// constructs such an array with its inlined vector constructor iterator, written here as an array placement new.

struct Object_140133FC0
{
    Object_140133FC0();   // 0x0000000140133FC0

    char aData[0x8];
};

inline void* operator new[](unsigned long long nSize, void* pWhere)
{
    return pWhere;
}

extern Object_140133FC0 g_0000000141E122D0[8];   // 0x0000000141E122D0

// 0x000000014002F750
void sub_000000014002F750()
{
    new (g_0000000141E122D0) Object_140133FC0[8];
}
