typedef void* (*Fn_14112EB80)(void*, void*);

struct Obj_14112EB80
{
    void* pUnk00;
    Fn_14112EB80 pfn;
    char aData[1];
};

// 0x000000014112EB80
void* sub_000000014112EB80(Obj_14112EB80* pThis, void* pTarget)
{
    Fn_14112EB80 pfn = pThis->pfn;
    char* pData = pThis->aData;
    return pfn(pTarget, pData);
}
