struct Obj1407CD0B0
{
    void* p0;
    void (*pfn8)(void* p1, void* p2);
};

// 0x00000001407CD0B0
void sub_00000001407CD0B0(Obj1407CD0B0* pThis, void** ppArg, void* p3)
{
    pThis->pfn8(*ppArg, p3);
}
