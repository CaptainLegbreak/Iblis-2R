// Passes the context at +8, the inner blocks at +0x10, +0x38 and +0x68, and the pointer at +0x60 to sub_0000000141085AA0.
struct Obj141088F80
{
    void* pUnk0;              // +0x00
    void* pContext;           // +0x08
    char aBlock10[0x28];      // +0x10
    char aBlock38[0x28];      // +0x38
    void* pValue60;           // +0x60
    char aBlock68[8];         // +0x68
};

void sub_0000000141085AA0(void* pContext, void* pBlock10, void* pBlock38, void* pValue60, void* pBlock68);   // 0x0000000141085AA0

// 0x0000000141088F80
void sub_0000000141088F80(Obj141088F80* pThis)
{
    sub_0000000141085AA0(pThis->pContext, pThis->aBlock10, pThis->aBlock38, pThis->pValue60, pThis->aBlock68);
}
