// Move-constructs the object into dst: the base constructor sets the base vtable (0x141717B20), the members are
// copied and the two owned pointers taken from src, then the derived vtable (0x1417535B0) is installed.
extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern const void* const g_00000001417535B0[];   // 0x00000001417535B0

struct Obj
{
    const void* const* vt;                  // 0x00
    void* pContext;                         // 0x08
    int nValue;                             // 0x10
    void* pFirst;                           // 0x18
    void* pSecond;                          // 0x20
};

// 0x00000001407BC670
Obj* sub_00000001407BC670(Obj* src, Obj* dst)
{
    dst->vt = g_0000000141717B20;
    dst->pContext = src->pContext;
    dst->nValue = src->nValue;
    dst->pFirst = src->pFirst;
    dst->pSecond = src->pSecond;
    src->pFirst = nullptr;
    src->pSecond = nullptr;
    dst->vt = g_00000001417535B0;
    return dst;
}
