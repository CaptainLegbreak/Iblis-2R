struct Obj14096E580;
struct Ops14096E580
{
    char pad0[0x48];
    void (*pfn48)(Obj14096E580* pObject, void* p2, void* p3, void* p4);
};
struct Obj14096E580
{
    char pad0[0x2E0];
    Ops14096E580* pOps;
};

// 0x000000014096E580
void sub_000000014096E580(Obj14096E580* pThis, void* p2, void* p3, void* p4)
{
    Ops14096E580* pOps = pThis->pOps;
    if (pOps)
        pOps->pfn48(pThis, p2, p3, p4);
}
