// Calls the object's callback at +8 with the context at +0x70, the two caller arguments and two inner members.
struct Obj141122740;
typedef void (*Fn141122740)(void* pContext, void* pArg1, void* pArg2, void* pMember38, void* pMember10);

struct Obj141122740
{
    void* pUnk0;                 // +0x00
    Fn141122740 pfnCallback;     // +0x08
    char aMember10[0x28];        // +0x10
    char aMember38[0x30];        // +0x38
    void* pContext68;            // +0x68
    void* pContext70;            // +0x70
};

// 0x0000000141122740
void sub_0000000141122740(Obj141122740* pThis, void* pArg1, void* pArg2)
{
    pThis->pfnCallback(pThis->pContext70, pArg1, pArg2, pThis->aMember38, pThis->aMember10);
}
