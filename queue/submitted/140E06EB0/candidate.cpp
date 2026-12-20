struct State_140E06EB0;

typedef int (*MainFn_140E06EB0)(State_140E06EB0* pState, void* pDst, unsigned long long* pnSize, void* pUser);
typedef int (*CheckFn_140E06EB0)(State_140E06EB0* pState, void* pUser);

struct Impl_140E06EB0
{
    MainFn_140E06EB0 pfnMain;           // 0x00
    char aPad08[0x18];
    CheckFn_140E06EB0 pfnCheck;         // 0x20
    char aPad28[0x40];
    void* pUser;                        // 0x68
    char aPad70[0x1010 - 0x70];
    int bLimited;                       // 0x1010
    char aPad1014[0x1AD0 - 0x1014];
    unsigned int nCount;                // 0x1AD0
};

struct State_140E06EB0
{
    int* pError;                        // 0x00
    Impl_140E06EB0* pImpl;              // 0x08
};

// Runs one step; reports 4 when the check asks to stop and 7 on a bad call or a failed step.
// 0x0000000140E06EB0
int sub_0000000140E06EB0(void* pDst, unsigned long long* pnSize, State_140E06EB0* pState)
{
    if (pState->pImpl->pfnCheck && pState->pImpl->pfnCheck(pState, pState->pImpl->pUser))
    {
        *pnSize = 0;
        *pState->pError = 4;
        return 0;
    }
    if (*pnSize <= 0 || (pState->pImpl->bLimited && pState->pImpl->nCount > 0x14))
    {
        *pState->pError = 7;
        return 0;
    }
    int nResult = pState->pImpl->pfnMain(pState, pDst, pnSize, pState->pImpl->pUser);
    if (nResult == 2)
    {
        *pState->pError = 7;
        return 0;
    }
    if (*pnSize == 0)
    {
        if (nResult == 1 || (pState->pImpl->pfnCheck && pState->pImpl->pfnCheck(pState, pState->pImpl->pUser)))
        {
            *pState->pError = 4;
            return 0;
        }
    }
    return 1;
}
