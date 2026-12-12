struct sub_00000001400AB570_State
{
    char _0000[0xDF69];
    bool bDF69;
};

extern char g_0000000141D67942;   // 0x0000000141D67942
sub_00000001400AB570_State* sub_00000001400D4F90(void* pContext);   // 0x00000001400D4F90

// 0x00000001400AB570
void sub_00000001400AB570(void* pContext, const int* pValue)
{
    const int nValue = *pValue;
    sub_00000001400AB570_State* pState = sub_00000001400D4F90(pContext);
    if (nValue && !g_0000000141D67942)
    {
        pState->bDF69 = true;
    }
    else
    {
        pState->bDF69 = false;
    }
}
