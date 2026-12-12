struct tm;
typedef long long __time64_t;
tm* __getgmtimebuf();
int common_gmtime_s(tm* pResult, const __time64_t* pTime);

// 0x0000000141583538
tm* sub_0000000141583538(const __time64_t* pTime)
{
    tm* pResult = nullptr;
    tm* pBuffer = __getgmtimebuf();
    if (pBuffer != nullptr)
    {
        if (common_gmtime_s(pBuffer, pTime) == 0)
            pResult = pBuffer;
    }
    return pResult;
}
