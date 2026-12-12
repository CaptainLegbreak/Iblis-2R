typedef void (*Fn1408C5F30)(void* p1, void* p2);
struct Obj1408C5F30
{
    void* p0;
    Fn1408C5F30 volatile pfn8;
};

// 0x00000001408C5F30
void sub_00000001408C5F30(Obj1408C5F30* pThis, void** ppArg1, void** ppArg2)
{
    pThis->pfn8(*ppArg1, *ppArg2);
}
