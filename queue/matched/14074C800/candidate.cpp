// Move-constructs the object into dst: the base constructor sets the base vtable (0x14162BCF0), the members are
// copied and the two owned pointers taken from src, then the derived vtable (0x1416669B0) is installed.
extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern const void* const g_00000001416669B0[];   // 0x00000001416669B0

struct Obj
{
    const void* const* vt;                  // 0x00
    void* pContext;                         // 0x08
    int nValue;                             // 0x10
    void* pFirst;                           // 0x18
    void* pSecond;                          // 0x20
};

// 0x000000014074C800
Obj* sub_000000014074C800(Obj* src, Obj* dst)
{
    dst->vt = g_000000014162BCF0;
    dst->pContext = src->pContext;
    dst->nValue = src->nValue;
    dst->pFirst = src->pFirst;
    dst->pSecond = src->pSecond;
    src->pFirst = nullptr;
    src->pSecond = nullptr;
    dst->vt = g_00000001416669B0;
    return dst;
}
