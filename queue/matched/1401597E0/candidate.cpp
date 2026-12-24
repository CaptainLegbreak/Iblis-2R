extern const char g_0000000141632330[];   // 0x0000000141632330

struct sub_00000001401597E0_Obj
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

void Object_1405FEA10(sub_00000001401597E0_Obj* pThis);   // 0x00000001405FEA10
// iblis: differs the base constructor, called with this only

// 0x00000001401597E0
sub_00000001401597E0_Obj* sub_00000001401597E0(sub_00000001401597E0_Obj* pThis)
{
    Object_1405FEA10(pThis);
    pThis->bA = true;
    pThis->bB = true;
    pThis->pVtbl = g_0000000141632330;
    pThis->p170 = 0;
    pThis->b178 = false;
    pThis->p180 = 0;
    pThis->p188 = 0;
    pThis->p190 = 0;
    pThis->b198 = true;
    pThis->nLimit = 2000000000;
    return pThis;
}
