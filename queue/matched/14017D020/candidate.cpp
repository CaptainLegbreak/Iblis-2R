struct Obj_14017D020 { char pad[0x124]; unsigned int dwFlags; };

// 0x000000014017D020
int sub_000000014017D020(Obj_14017D020* pThis)
{
    if (pThis)
        pThis->dwFlags &= ~0xEu;
    return 1;
}
