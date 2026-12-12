struct Handle_14066A0B0 { int nIndex; int nHigh; };
struct Obj_14066A0B0 { char pad[0x558]; int nCount; char pad55C[0xE88 - 0x55C]; bool aActive[1]; };

// 0x000000014066A0B0
bool sub_000000014066A0B0(Obj_14066A0B0* pObj, Handle_14066A0B0 tHandle)
{
    if (tHandle.nIndex >= 0 && tHandle.nIndex < pObj->nCount && tHandle.nHigh == 0 && pObj->aActive[tHandle.nIndex])
        return true;
    return false;
}
