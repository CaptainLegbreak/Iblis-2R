// Dynamic initializer (the compiler's ??__E symbol) of a global array of 128 objects of 0x4 bytes. The compiler
// constructs such an array with its inlined vector constructor iterator, written here as an array placement new.

struct Object_1405D6C70
{
    Object_1405D6C70();   // 0x00000001405D6C70

    char aData[0x4];
};

inline void* operator new[](unsigned long long nSize, void* pWhere)
{
    return pWhere;
}

extern Object_1405D6C70 g_0000000141DCBEB0[128];   // 0x0000000141DCBEB0

// 0x00000001400569D0
void sub_00000001400569D0()
{
    new (g_0000000141DCBEB0) Object_1405D6C70[128];
}
