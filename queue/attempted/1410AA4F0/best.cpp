typedef void* (*Fn_1410AA4F0)(void*, void*);

struct Obj_1410AA4F0
{
    void* pUnk00;
    Fn_1410AA4F0 pfn;
    char aData[1];
};

// 0x00000001410AA4F0
void* sub_00000001410AA4F0(Obj_1410AA4F0* pThis, void* pTarget)
{
    Fn_1410AA4F0 pfn = pThis->pfn;
    char* pData = pThis->aData;
    return pfn(pTarget, pData);
}
