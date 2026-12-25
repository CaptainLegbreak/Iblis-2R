void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
struct Async_140AAFE50
{
    void* p00;                              // 0x00
    void* tResult;                          // 0x08
};
bool sub_0000000140ABA020(void* pState, void* pResult);   // 0x0000000140ABA020
// iblis: differs this caller tests the result in al; the other declarations drop it
struct Status_140AAFE50
{
    int nValue;
    Status_140AAFE50(int n) : nValue(n) {}
};
struct Client_140AAFE50
{
    char pad000[0x138];
    Async_140AAFE50* pAsync;                     // 0x138

    Status_140AAFE50 GetResult(void** ppResult);
};

// Fetches the result of the client's async operation: 1 when it is there, 2 when it is not.
// 0x0000000140AAFE50
Status_140AAFE50 Client_140AAFE50::GetResult(void** ppResult)
{
    if (!pAsync)
    {
        sub_0000000140B57020("tact", 4, "<>", 0, "Unable to get the result of async op. Invalid tact instance.");
        return 2;
    }
    if (sub_0000000140ABA020(&pAsync->tResult, *ppResult))
        return 2;
    return 1;
}
