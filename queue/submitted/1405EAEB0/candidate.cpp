struct Obj1405EAEB0
{
    char pad0[0x30];
    void* p30;
    int n38;
    short n3C;
};

// 0x00000001405EAEB0
Obj1405EAEB0* sub_00000001405EAEB0(Obj1405EAEB0* pThis)
{
    pThis->p30 = nullptr;
    pThis->n38 = 0;
    pThis->n3C = 0;
    return pThis;
}
