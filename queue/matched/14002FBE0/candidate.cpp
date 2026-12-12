// Dynamic initializer (the compiler's ??__E symbol) of a global array of 16 objects of 0x1C bytes. The compiler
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

extern Object_14014E270 g_0000000141E12330[16];   // 0x0000000141E12330

// 0x000000014002FBE0
void sub_000000014002FBE0()
{
    new (g_0000000141E12330) Object_14014E270[16];
}
