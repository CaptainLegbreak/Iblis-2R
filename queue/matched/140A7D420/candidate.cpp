struct Inner_140A7D420 { int n; };
struct Obj_140A7D420 { void* vtbl; Inner_140A7D420 inner; };
bool sub_0000000140A61770(Inner_140A7D420* pInner, void* pArg, const int* pCount);   // 0x0000000140A61770

// 0x0000000140A7D420
bool sub_0000000140A7D420(Obj_140A7D420* pThis, void* pArg, const int* pCount)
{
    if (*pCount > 0)
        return false;
    return sub_0000000140A61770(&pThis->inner, pArg, pCount);
}
