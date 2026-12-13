int sub_00000001402C0640(void* pContext, void* pUnit, int* pResult);   // 0x00000001402C0640

typedef int (*Callback_1402C1C90)(void* pContext, void* pUnit, int* pResult);

void sub_00000001402C0850(void* pGame, void* pRoom, int* pResult, void* pUnit, int nX, int nY, int nRadius, void* pFilter, Callback_1402C1C90 pfnCallback);   // 0x00000001402C0850

// 0x00000001402C1C90
int sub_00000001402C1C90(void* pGame, void* pRoom, void* pUnit, int nX, int nY, int nRadius, void* pFilter)
{
    int nResult = 0;
    sub_00000001402C0850(pGame, pRoom, &nResult, pUnit, nX, nY, nRadius, pFilter, sub_00000001402C0640);
    return nResult;
}
