struct Ops1409683B0
{
    void* pad0[3];
    void (*pfn18)(void* p1, void* p2, void* p3);
};
struct Owner1409683B0
{
    char pad0[0x60];
    Ops1409683B0* pOps;
};
struct Obj1409683B0
{
    char pad0[0x18];
    Owner1409683B0* pOwner;
    char pad20[0x40];
    void* p60;
};

// 0x00000001409683B0
void sub_00000001409683B0(Obj1409683B0* pThis, void* p2, void* p3)
{
    pThis->pOwner->pOps->pfn18(pThis->p60, p2, p3);
}
