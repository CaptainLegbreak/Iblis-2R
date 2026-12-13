extern const int g_00000001416D04E8[];   // 0x00000001416D04E8
struct Obj_141038EF0 { char pad[0x11C]; int nIndex; };

// 0x0000000141038EF0
int sub_0000000141038EF0(Obj_141038EF0* pThis)
{
    return g_00000001416D04E8[pThis->nIndex];
}
