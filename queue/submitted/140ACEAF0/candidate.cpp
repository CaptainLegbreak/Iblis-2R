// Forwards to sub_0000000140AE45E0 with the context at +8, the flag byte at +0x10 and a constant true.
struct Obj140ACEAF0
{
    void* pUnk0;            // +0x00
    void* pContext;         // +0x08
    bool bFlag;             // +0x10
};

void sub_0000000140AE45E0(void* pContext, void* pArg1, void* pArg2, bool bFlag, bool bOn, void* pArg3, void* pArg4);   // 0x0000000140AE45E0

// 0x0000000140ACEAF0
void sub_0000000140ACEAF0(Obj140ACEAF0* pThis, void* pArg1, void* pArg2, void* pArg3, void* pArg4)
{
    sub_0000000140AE45E0(pThis->pContext, pArg1, pArg2, pThis->bFlag, true, pArg3, pArg4);
}
