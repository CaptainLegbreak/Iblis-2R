struct Obj_140B24E10 { void* vtbl; void* pHandle; char pad[0x28]; bool bDone; };

// 0x0000000140B24E10
bool sub_0000000140B24E10(const Obj_140B24E10* pThis)
{
    return !pThis->pHandle || pThis->bDone;
}
