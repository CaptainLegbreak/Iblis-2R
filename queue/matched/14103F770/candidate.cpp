struct Vector3_000000014103F770
{
    float a[3];
    Vector3_000000014103F770() {}
};

typedef Vector3_000000014103F770 (*Getter_000000014103F770)(void* pFirst);

struct Bound_000000014103F770
{
    void* pFirst;     // 0x00
    void* pUnknown;   // 0x08
    void* pSecond;    // 0x10
};

// 0x000000014103F770
void sub_000000014103F770(Bound_000000014103F770* pBound, void* pUnused, Getter_000000014103F770 pfnGet, Vector3_000000014103F770* pOut)
{
    *pOut = pfnGet(pBound->pFirst);
}
