// Dynamic initializer (the compiler's ??__E symbol) of a global array of 32 objects of 0x1C bytes. The compiler
// constructs such an array with its inlined vector constructor iterator, written here as an array placement new.

struct Object_14014E270
{
    Object_14014E270();   // 0x000000014014E270

    char aData[0x1C];
};

inline void* operator new[](unsigned long long nSize, void* pWhere)
{
    return pWhere;
}

extern Object_14014E270 g_0000000141E124F0[32];   // 0x0000000141E124F0

// 0x000000014002FC20
void sub_000000014002FC20()
{
    new (g_0000000141E124F0) Object_14014E270[32];
}
