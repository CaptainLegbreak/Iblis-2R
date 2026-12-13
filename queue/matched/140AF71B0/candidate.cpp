struct Inner_140AF71B0 { int n; };
struct Obj_140AF71B0 { void* vtbl; Inner_140AF71B0 inner; };
bool sub_0000000140ADB500(Inner_140AF71B0* pInner, void* pArg, const int* pCount);   // 0x0000000140ADB500

// 0x0000000140AF71B0
bool sub_0000000140AF71B0(Obj_140AF71B0* pThis, void* pArg, const int* pCount)
{
    if (*pCount > 0)
        return false;
    return sub_0000000140ADB500(&pThis->inner, pArg, pCount);
}
