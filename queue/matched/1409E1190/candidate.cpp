struct Obj1409E1190;
struct Ops1409E1190
{
    char pad0[0x48];
    void (*pfn48)(Obj1409E1190* pObject, void* p2, void* p3, void* p4);
};
struct Obj1409E1190
{
    char pad0[0x2E0];
    Ops1409E1190* pOps;
};

// 0x00000001409E1190
void sub_00000001409E1190(Obj1409E1190* pThis, void* p2, void* p3, void* p4)
{
    Ops1409E1190* pOps = pThis->pOps;
    if (pOps)
        pOps->pfn48(pThis, p2, p3, p4);
}
