struct Obj_14042C980 { char pad[0x124]; unsigned int dwFlags; };

// 0x000000014042C980
int sub_000000014042C980(void* pUnused, Obj_14042C980* pUnit)
{
    if (pUnit)
        pUnit->dwFlags |= 0xE;
    return 1;
}
