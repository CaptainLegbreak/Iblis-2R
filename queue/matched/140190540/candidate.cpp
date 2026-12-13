extern const char g_000000014171E4A0[];   // 0x000000014171E4A0

struct sub_0000000140190540_Obj
{
    const void* pVtbl;
    char pad8[0x80];
    int nLimit;   // 0x88
    char pad8C[0xDC];
    bool bA;   // 0x168
    bool bB;   // 0x169
    char pad16A[6];
    void* p170;
    bool b178;
    char pad179[7];
    void* p180;
    void* p188;
    void* p190;
    bool b198;
};

void sub_000000014066E350(sub_0000000140190540_Obj* pThis);   // 0x000000014066E350
// iblis: differs the base constructor, called with this only

// 0x0000000140190540
sub_0000000140190540_Obj* sub_0000000140190540(sub_0000000140190540_Obj* pThis)
{
    sub_000000014066E350(pThis);
    pThis->bA = true;
    pThis->bB = true;
    pThis->pVtbl = g_000000014171E4A0;
    pThis->p170 = 0;
    pThis->b178 = false;
    pThis->p180 = 0;
    pThis->p188 = 0;
    pThis->p190 = 0;
    pThis->b198 = true;
    pThis->nLimit = 2000000000;
    return pThis;
}
