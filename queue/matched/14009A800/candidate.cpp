struct sub_000000014009A800_State
{
    char _0000[0xDF69];
    bool bDF69;
};

extern char g_0000000141C78731;   // 0x0000000141C78731
sub_000000014009A800_State* sub_00000001400BD800(void* pContext);   // 0x00000001400BD800

// 0x000000014009A800
void sub_000000014009A800(void* pContext, const int* pValue)
{
    const int nValue = *pValue;
    sub_000000014009A800_State* pState = sub_00000001400BD800(pContext);
    if (nValue && !g_0000000141C78731)
    {
        pState->bDF69 = true;
    }
    else
    {
        pState->bDF69 = false;
    }
}
