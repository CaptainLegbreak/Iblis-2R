struct Obj_140478030 { char pad[0x124]; unsigned int dwFlags; };

// 0x0000000140478030
int sub_0000000140478030(void* pUnused, Obj_140478030* pUnit)
{
    if (pUnit)
        pUnit->dwFlags |= 0xE;
    return 1;
}
