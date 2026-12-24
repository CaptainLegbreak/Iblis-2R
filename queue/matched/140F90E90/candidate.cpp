struct Data_140F90E90 { char pad[0x78]; float fValue; };
struct Obj_140F90E90 { void* p0; Data_140F90E90* pData; };

// 0x0000000140F90E90
float sub_0000000140F90E90(const Obj_140F90E90* pObj)
{
    if (!pObj)
        return 0.0f;
    return pObj->pData->fValue;
}
