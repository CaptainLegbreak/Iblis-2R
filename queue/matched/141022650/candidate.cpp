struct sub_0000000141022650_Args
{
    void* p00;
    char _08[0x8];
    void* p10;
    char _18[0x8];
    void* p20;
    char _28[0x8];
    void* p30;
    char _38[0x8];
    int n40;
    char _44[0xC];
    void* p50;
};

typedef void (*sub_0000000141022650_Fn)(void*, void*, void*, void*, int, void*);

// 0x0000000141022650
void sub_0000000141022650(sub_0000000141022650_Args* pArgs, void* pUnused, sub_0000000141022650_Fn pfnCall)
{
    pfnCall(pArgs->p00, pArgs->p10, pArgs->p20, pArgs->p30, pArgs->n40, pArgs->p50);
}
