typedef void (*PFN140442A90)(void* pArg, int nArg);

struct D2Callable140442A90Strc
{
    void* pVtable;                      // 0x00
    PFN140442A90 pfn;                   // 0x08
};

// non-original: the parameter as a one-member struct passed by value, which gives the original's home slots
struct Param1_140442A90 { void** value; };
// 0x0000000140442A90
void sub_0000000140442A90(D2Callable140442A90Strc* pCallable, Param1_140442A90 ppArg_p, int* pnArg)
{
    void** ppArg = ppArg_p.value;
    PFN140442A90 pfn = *(PFN140442A90 volatile*)&pCallable->pfn;
    pfn(*ppArg, *pnArg);
}
