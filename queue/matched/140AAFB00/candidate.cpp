void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
void sub_0000000140ABA020(void* pState, void* pResult);   // 0x0000000140ABA020

struct AsyncOp_140AAFB00
{
    void* p0;
    char tState[1];                // +0x08
};

struct Callback_140AAFB00
{
    void (*pfnCallback)(int nStatus, void* pContext);
    void* pContext;
};

// Reads the result of an async tact operation and reports success (2) or failure (1) to the callback.
// 0x0000000140AAFB00
void sub_0000000140AAFB00(Callback_140AAFB00* pCallback, AsyncOp_140AAFB00* pOp, void* pResult)
{
    unsigned char bResult;
    if (!pOp)
    {
        sub_0000000140B57020("tact", 4, "<>", 0, "Unable to get the result of async op. Invalid tact instance.");
        bResult = 3;
    }
    else
    {
        bResult = ((unsigned char (*)(void*, void*))sub_0000000140ABA020)(pOp->tState, pResult);
    }
    int nStatusLocal = (bResult != 0) + 1;
    int& nStatus = nStatusLocal;
    if (pCallback && pCallback->pfnCallback)
        pCallback->pfnCallback(nStatus, pCallback->pContext);
}
