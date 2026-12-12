struct Obj_140EA65D0 { char pad[0x20]; void* pData; int nCount; };

// 0x0000000140EA65D0
bool sub_0000000140EA65D0(const Obj_140EA65D0* pThis)
{
    return !pThis->pData || !pThis->nCount;
}
