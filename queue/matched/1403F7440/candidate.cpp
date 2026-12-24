typedef void (*PFN1403F7440)(void* pArg, int nArg);

struct D2Callable140442A90Strc
{
    void* pVtable;                      // 0x00
    PFN1403F7440 pfn;                   // 0x08
};

// non-original: the parameter as a one-member struct passed by value, which gives the original's home slots
struct Param1_1403F7440 { void** value; };
// 0x00000001403F7440
void sub_00000001403F7440(D2Callable140442A90Strc* pCallable, Param1_1403F7440 ppArg_p, int* pnArg)
{
    void** ppArg = ppArg_p.value;
    PFN1403F7440 pfn = *(PFN1403F7440 volatile*)&pCallable->pfn;
    pfn(*ppArg, *pnArg);
}
