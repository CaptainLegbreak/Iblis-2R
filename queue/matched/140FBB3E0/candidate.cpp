struct Vector2_0000000140FBB3E0
{
    float a[2];
    Vector2_0000000140FBB3E0() {}
};

typedef Vector2_0000000140FBB3E0 (*Getter_0000000140FBB3E0)(void* pFirst, void* pSecond);

struct Bound_0000000140FBB3E0
{
    void* pFirst;     // 0x00
    void* pUnknown;   // 0x08
    void* pSecond;    // 0x10
};

// 0x0000000140FBB3E0
void sub_0000000140FBB3E0(Bound_0000000140FBB3E0* pBound, void* pUnused, Getter_0000000140FBB3E0 pfnGet, Vector2_0000000140FBB3E0* pOut)
{
    *pOut = pfnGet(pBound->pFirst, pBound->pSecond);
}
