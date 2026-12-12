struct Vector2_000000014103F6B0
{
    float a[2];
    Vector2_000000014103F6B0() {}
};

typedef Vector2_000000014103F6B0 (*Getter_000000014103F6B0)(void* pFirst, void* pSecond);

struct Bound_000000014103F6B0
{
    void* pFirst;     // 0x00
    void* pUnknown;   // 0x08
    void* pSecond;    // 0x10
};

// 0x000000014103F6B0
void sub_000000014103F6B0(Bound_000000014103F6B0* pBound, void* pUnused, Getter_000000014103F6B0 pfnGet, Vector2_000000014103F6B0* pOut)
{
    *pOut = pfnGet(pBound->pFirst, pBound->pSecond);
}
