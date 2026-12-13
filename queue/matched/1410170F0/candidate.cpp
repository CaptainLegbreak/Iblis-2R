struct Args_0170F0
{
    void* p0;
    char pad8[8];
    void* p10;
    char pad18[8];
    void* p20;
    char pad28[8];
    void* p30;
    char pad38[8];
    void* p40;
    char pad48[8];
    int n50;
    char pad54[0xC];
    void* p60;
};

typedef void* (*Call_0170F0)(void*, void*, void*, void*, void*, int, void*);

// 0x00000001410170F0
void* sub_00000001410170F0(Args_0170F0* pArgs, void* pUnused, Call_0170F0 pfnCall)
{
    return pfnCall(pArgs->p0, pArgs->p10, pArgs->p20, pArgs->p30, pArgs->p40, pArgs->n50, pArgs->p60);
}
