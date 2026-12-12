struct Data_141015160 { char pad[0x78]; float fValue; };
struct Obj_141015160 { void* p0; Data_141015160* pData; };

// 0x0000000141015160
float sub_0000000141015160(const Obj_141015160* pObj)
{
    if (!pObj)
        return 0.0f;
    return pObj->pData->fValue;
}
