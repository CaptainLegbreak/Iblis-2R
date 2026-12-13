struct sub_0000000140FC6E70_Args
{
    void* p00;
    char _08[0x8];
    void* p10;
    char _18[0x8];
    void* p20;
    char _28[0x8];
    int n30;
    char _34[0xC];
    int n40;
    char _44[0xC];
    void* p50;
};

typedef void (*sub_0000000140FC6E70_Fn)(void*, void*, void*, int, int, void*);

// 0x0000000140FC6E70
void sub_0000000140FC6E70(sub_0000000140FC6E70_Args* pArgs, void* pUnused, sub_0000000140FC6E70_Fn pfnCall)
{
    pfnCall(pArgs->p00, pArgs->p10, pArgs->p20, pArgs->n30, pArgs->n40, pArgs->p50);
}
