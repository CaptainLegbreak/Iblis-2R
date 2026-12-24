struct tm;
typedef long long __time64_t;
tm* __getgmtimebuf();
int common_localtime_s(tm* pResult, const __time64_t* pTime);

// 0x00000001414FC688
tm* sub_00000001414FC688(const __time64_t* pTime)
{
    tm* pResult = nullptr;
    tm* pBuffer = __getgmtimebuf();
    if (pBuffer != nullptr)
    {
        if (common_localtime_s(pBuffer, pTime) != 0)
            pBuffer = nullptr;
        pResult = pBuffer;
    }
    return pResult;
}
