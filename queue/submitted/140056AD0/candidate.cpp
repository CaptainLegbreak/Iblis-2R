// Dynamic initializer (the compiler's ??__E symbol) of a global array of 128 objects of 0x4 bytes. The compiler
// constructs such an array with its inlined vector constructor iterator, written here as an array placement new.

struct Object_140646620
{
    Object_140646620();   // 0x0000000140646620

    char aData[0x4];
};

inline void* operator new[](unsigned long long nSize, void* pWhere)
{
    return pWhere;
}

extern Object_140646620 g_0000000141EBB280[128];   // 0x0000000141EBB280

// 0x0000000140056AD0
void sub_0000000140056AD0()
{
    new (g_0000000141EBB280) Object_140646620[128];
}
