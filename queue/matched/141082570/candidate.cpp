struct D2Args141082570Strc
{
    int n0;                             // 0x00
    void* p8;                           // 0x08
    void* p10;                          // 0x10
    void* p18;                          // 0x18
    void* p20;                          // 0x20
    void* p28;                          // 0x28
    void* p30;                          // 0x30
};

typedef void (*PFN141082570)(int n1, void* p2, void* p3, void* p4);

// Calls the given function with the arguments stored in the record.
// 0x0000000141082570
void sub_0000000141082570(D2Args141082570Strc* pArgs, void* pUnused, PFN141082570 pfn)
{
    pfn(pArgs->n0, pArgs->p10, pArgs->p20, pArgs->p30);
}
