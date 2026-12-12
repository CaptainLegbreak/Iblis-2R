struct Obj_1401C2F80 { char pad[0x124]; unsigned int dwFlags; };

// 0x00000001401C2F80
int sub_00000001401C2F80(Obj_1401C2F80* pThis)
{
    if (pThis)
        pThis->dwFlags &= ~0xEu;
    return 1;
}
