typedef void (*PFN140D65020)(void* p1, void* p2, void* p3);

struct D2Object140D65020Strc
{
    void* p0;                           // 0x00
    PFN140D65020 pfn;                   // 0x08
};

// 0x0000000140D65020
void sub_0000000140D65020(D2Object140D65020Strc* pObject, void** ppArg, void* p2, void* p3)
{
    void* pArg = *ppArg;
    PFN140D65020 pfn = pObject->pfn;
    pfn(pArg, p2, p3);
}
