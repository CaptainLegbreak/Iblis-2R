struct Obj_1401FE8F0 { char pad[0x124]; unsigned int dwFlags; };

// 0x00000001401FE8F0
int sub_00000001401FE8F0(Obj_1401FE8F0* pThis)
{
    if (pThis)
        pThis->dwFlags |= 0x40;
    return 1;
}
