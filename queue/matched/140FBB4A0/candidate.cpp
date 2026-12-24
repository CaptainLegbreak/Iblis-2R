struct Vector3_0000000140FBB4A0
{
    float a[3];
    Vector3_0000000140FBB4A0() {}
};

typedef Vector3_0000000140FBB4A0 (*Getter_0000000140FBB4A0)(void* pFirst);

struct Bound_0000000140FBB4A0
{
    void* pFirst;     // 0x00
    void* pUnknown;   // 0x08
    void* pSecond;    // 0x10
};

// 0x0000000140FBB4A0
void sub_0000000140FBB4A0(Bound_0000000140FBB4A0* pBound, void* pUnused, Getter_0000000140FBB4A0 pfnGet, Vector3_0000000140FBB4A0* pOut)
{
    *pOut = pfnGet(pBound->pFirst);
}
