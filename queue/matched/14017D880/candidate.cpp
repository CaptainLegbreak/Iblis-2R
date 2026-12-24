struct Obj_14017D880 { char pad[0x124]; unsigned int dwFlags; };

// 0x000000014017D880
int sub_000000014017D880(Obj_14017D880* pThis)
{
    if (pThis)
        pThis->dwFlags |= 0xE;
    return 1;
}
