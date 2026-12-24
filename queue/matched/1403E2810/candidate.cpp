struct Obj1403E2810
{
    void* p0;
    void (*pfn8)(void* p1, void* p2);
    void* p10;
};

// 0x00000001403E2810
void sub_00000001403E2810(Obj1403E2810* pThis, void** ppArg)
{
    pThis->pfn8(*ppArg, pThis->p10);
}
