struct Handle_1405FA770 { int nIndex; int nHigh; };
struct Obj_1405FA770 { char pad[0x558]; int nCount; char pad55C[0xE88 - 0x55C]; bool aActive[1]; };

// 0x00000001405FA770
bool sub_00000001405FA770(Obj_1405FA770* pObj, Handle_1405FA770 tHandle)
{
    if (tHandle.nIndex >= 0 && tHandle.nIndex < pObj->nCount && tHandle.nHigh == 0 && pObj->aActive[tHandle.nIndex])
        return true;
    return false;
}
