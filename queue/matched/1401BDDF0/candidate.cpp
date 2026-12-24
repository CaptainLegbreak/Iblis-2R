struct Obj_1401BDDF0 { char pad[0x124]; unsigned int dwFlags; };

// 0x00000001401BDDF0
int sub_00000001401BDDF0(Obj_1401BDDF0* pThis)
{
    if (pThis)
        pThis->dwFlags |= 0x40;
    return 1;
}
