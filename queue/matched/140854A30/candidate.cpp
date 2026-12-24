typedef void (*Fn140854A30)(void* p1, void* p2);
struct Obj140854A30
{
    void* p0;
    Fn140854A30 volatile pfn8;
};

// The parameter is a small class of its own: that decides which register it is kept in.
struct Arg1_140854A30
{
    void** ppArg1;
    Arg1_140854A30(void** ppArg1In) : ppArg1(ppArg1In) {}
};

// 0x0000000140854A30
void sub_0000000140854A30(Obj140854A30* pThis, Arg1_140854A30 tArg1, void** ppArg2)
{
    pThis->pfn8(*tArg1.ppArg1, *ppArg2);
}
