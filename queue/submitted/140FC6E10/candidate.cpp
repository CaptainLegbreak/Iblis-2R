struct sub_0000000140FC6E10_Args
{
    void* p00;
    char _08[0x8];
    void* p10;
    char _18[0x8];
    int n20;
    char _24[0xC];
    int n30;
    char _34[0xC];
    void* p40;
    char _48[0x8];
    void* p50;
};

typedef void (*sub_0000000140FC6E10_Fn)(void*, void*, int, int, void*, void*);

// 0x0000000140FC6E10
void sub_0000000140FC6E10(sub_0000000140FC6E10_Args* pArgs, void* pUnused, sub_0000000140FC6E10_Fn pfnCall)
{
    pfnCall(pArgs->p00, pArgs->p10, pArgs->n20, pArgs->n30, pArgs->p40, pArgs->p50);
}
