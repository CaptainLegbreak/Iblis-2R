// Stores 0x141622320 of the value at +0x00 into the byte at +0x08.

struct sub_00000001416223E0_Context
{
    void* pSource;                                   // +0x00
    char* pResult;                                   // +0x08
};

char sub_0000000141622320(void* pSource);   // 0x0000000141622320

// 0x00000001416223E0
void sub_00000001416223E0(sub_00000001416223E0_Context* pContext)
{
    *pContext->pResult = sub_0000000141622320(pContext->pSource);
}
