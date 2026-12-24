struct Obj_140E22300 { char pad[0x20]; void* pData; int nCount; };

// 0x0000000140E22300
bool sub_0000000140E22300(const Obj_140E22300* pThis)
{
    return !pThis->pData || !pThis->nCount;
}
