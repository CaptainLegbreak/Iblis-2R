extern const int g_00000001415E8598[];   // 0x00000001415E8598
struct Obj_140FB4C20 { char pad[0x11C]; int nIndex; };

// 0x0000000140FB4C20
int sub_0000000140FB4C20(Obj_140FB4C20* pThis)
{
    return g_00000001415E8598[pThis->nIndex];
}
