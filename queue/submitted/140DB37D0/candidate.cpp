struct D2Interface140DB37D0Strc;

struct D2Interface140DB37D0Vtbl
{
    void* apfn[0x26];
    void (*pfn130)(D2Interface140DB37D0Strc* pThis, void* p1, void* p2, void* p3);   // 0x130
};

struct D2Interface140DB37D0Strc
{
    D2Interface140DB37D0Vtbl* pVtbl;   // 0x00
};

struct D2Object140DB37D0Strc
{
    char pad0x00[0xC8];
    D2Interface140DB37D0Strc* pInterface;   // 0xC8
};

// The slot is read through a volatile pointer: the original loads it into a register (r10) and jumps there rather
// than jumping through memory; no plain form found reproduces that.
// 0x0000000140DB37D0
void sub_0000000140DB37D0(D2Object140DB37D0Strc* pObject, void* p1, void* p2, void* p3)
{
    D2Interface140DB37D0Strc* pInterface = pObject->pInterface;
    void (*pfn)(D2Interface140DB37D0Strc*, void*, void*, void*) = *(void (* volatile*)(D2Interface140DB37D0Strc*, void*, void*, void*))&pInterface->pVtbl->pfn130;
    pfn(pInterface, p1, p2, p3);
}
