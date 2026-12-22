typedef void (*Fn1408C5F30)(void* p1, void* p2);
struct Obj1408C5F30
{
    void* p0;
    Fn1408C5F30 volatile pfn8;
};

// The parameter is a small class of its own: that decides which register it is kept in.
struct Arg1_1408C5F30
{
    void** ppArg1;
    Arg1_1408C5F30(void** ppArg1In) : ppArg1(ppArg1In) {}
};

// 0x00000001408C5F30
void sub_00000001408C5F30(Obj1408C5F30* pThis, Arg1_1408C5F30 tArg1, void** ppArg2)
{
    pThis->pfn8(*tArg1.ppArg1, *ppArg2);
}
