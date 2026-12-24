int sub_000000014028C2A0(void* pContext, void* pUnit, int* pResult);   // 0x000000014028C2A0

typedef int (*Callback_14028D8C0)(void* pContext, void* pUnit, int* pResult);

void sub_000000014028C4A0(void* pGame, void* pRoom, int* pResult, void* pUnit, int nX, int nY, int nRadius, void* pFilter, Callback_14028D8C0 pfnCallback);   // 0x000000014028C4A0

// 0x000000014028D8C0
int sub_000000014028D8C0(void* pGame, void* pRoom, void* pUnit, int nX, int nY, int nRadius, void* pFilter)
{
    int nResult = 0;
    sub_000000014028C4A0(pGame, pRoom, &nResult, pUnit, nX, nY, nRadius, pFilter, sub_000000014028C2A0);
    return nResult;
}
