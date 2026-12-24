struct D2Args1405ADFD0Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
    void* p10;                          // 0x10
    void* p18;                          // 0x18
    void* p20;                          // 0x20
    void* p28;                          // 0x28
    void* p30;                          // 0x30
};

typedef void (*PFN1405ADFD0)(void* p1, void* p2, void* p3, void* p4);

// Calls the given function with the arguments stored in the record.
// 0x00000001405ADFD0
void sub_00000001405ADFD0(D2Args1405ADFD0Strc* pArgs, void* pUnused, PFN1405ADFD0 pfn)
{
    pfn(pArgs->p0, pArgs->p10, pArgs->p20, pArgs->p30);
}
