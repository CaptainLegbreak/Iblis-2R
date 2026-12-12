struct Obj1403DFE50
{
    void* p0;
    void (*pfn8)(void* p1, void* p2);
    void* p10;
};

// 0x00000001403DFE50
void sub_00000001403DFE50(Obj1403DFE50* pThis, void** ppArg)
{
    pThis->pfn8(*ppArg, pThis->p10);
}
