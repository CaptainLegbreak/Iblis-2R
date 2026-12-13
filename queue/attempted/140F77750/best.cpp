// Constructs the object in place (a placement new that checks for null): the base part first, then the members
// cleared and the vtable set.
typedef unsigned long long size_t;
struct InPlace_140F77750 {};
inline void* __cdecl operator new(size_t _Size, void* _Where, InPlace_140F77750) noexcept { (void)_Size; return _Where; }

extern void* g_00000001417B1AF0[];   // 0x00000001417B1AF0

struct Pair_140F77750
{
    int nFirst = 0;
    int nSecond = 0;
};

struct Base_140F77750
{
    Base_140F77750();   // 0x0000000140F77360
    void** pVtbl;                  // 0x00
};

struct Object_140F77750 : Base_140F77750
{
    Pair_140F77750 tPair;          // 0x08
    int n10;                       // 0x10
    short n14;                     // 0x14
    int n18 = 0;                   // 0x18
    unsigned char aUnknown1C[0x1C];
    void* p38;                     // 0x38
    void* p40;                     // 0x40
    void* p48;                     // 0x48
    void* p50;                     // 0x50
    unsigned char aUnknown58[8];
    void* p60;                     // 0x60
    void* p68;                     // 0x68
    void* p70;                     // 0x70
    void* p78;                     // 0x78

    Object_140F77750()
    {
        n10 = 0;
        n14 = 0;
        p38 = nullptr;
        p40 = nullptr;
        p48 = nullptr;
        p50 = nullptr;
        p60 = nullptr;
        p68 = nullptr;
        p70 = nullptr;
        p78 = nullptr;
        pVtbl = g_00000001417B1AF0;
    }
};

// 0x0000000140F77750
Object_140F77750* sub_0000000140F77750(void* pWhere)
{
    return new (pWhere, InPlace_140F77750()) Object_140F77750();
}
