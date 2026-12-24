struct Obj1400975E0
{
    void* p0;
    int (*pfn8)(Obj1400975E0* pThis);
};

// 0x00000001400975E0
bool sub_00000001400975E0(Obj1400975E0* pThis)
{
    return pThis->pfn8(pThis) != 0;
}
