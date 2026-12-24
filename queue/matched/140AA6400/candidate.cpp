extern "C" __declspec(dllimport) void SetLastError(unsigned long dwErrCode);

int sub_0000000140AA47C0(void* a1, const char* a2, void* a3, void* a4, void* a5, void* a6, void* a7, int a8);   // 0x0000000140AA47C0

static __declspec(thread) int g_LastError_140AA6400;

// Runs 0x140AA47C0 on a non-empty string (a result of 3 becomes 0); an empty or missing string sets error 87 (invalid parameter) and returns 0.
// 0x0000000140AA6400
int sub_0000000140AA6400(void* a1, const char* pszText, void* a3)
{
    if (!pszText || !*pszText)
    {
        g_LastError_140AA6400 = 87;
        SetLastError(87);
        return 0;
    }
    int nResult = sub_0000000140AA47C0(a1, pszText, a3, nullptr, nullptr, nullptr, nullptr, 0);
    if (nResult == 3)
        nResult = 0;
    return nResult;
}
