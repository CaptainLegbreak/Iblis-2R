struct Args_FC6EA0
{
    void* p0;
    char pad8[8];
    void* p10;
    char pad18[8];
    void* p20;
    char pad28[8];
    int n30;
    char pad34[0xC];
    int n40;
    char pad44[0xC];
    void* p50;
    char pad58[8];
    void* p60;
};

typedef void* (*Call_FC6EA0)(void*, void*, void*, int, int, void*, void*);

// 0x0000000140FC6EA0
void* sub_0000000140FC6EA0(Args_FC6EA0* pArgs, void* pUnused, Call_FC6EA0 pfnCall)
{
    return pfnCall(pArgs->p0, pArgs->p10, pArgs->p20, pArgs->n30, pArgs->n40, pArgs->p50, pArgs->p60);
}
