struct D2Args141017090Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
    void* p10;                          // 0x10
    void* p18;                          // 0x18
    int n20;                            // 0x20
    void* p28;                          // 0x28
    int n30;                            // 0x30
};

typedef void (*PFN141017090)(void* p1, void* p2, int n3, int n4);

// Calls the given function with the arguments stored in the record.
// 0x0000000141017090
void sub_0000000141017090(D2Args141017090Strc* pArgs, void* pUnused, PFN141017090 pfn)
{
    pfn(pArgs->p0, pArgs->p10, pArgs->n20, pArgs->n30);
}
