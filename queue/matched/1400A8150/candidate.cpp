struct Obj1400A8150
{
    void* p0;
    int (*pfn8)(Obj1400A8150* pThis);
};

// 0x00000001400A8150
bool sub_00000001400A8150(Obj1400A8150* pThis)
{
    return pThis->pfn8(pThis) != 0;
}
