// A presence-update callback: logs the error code when the request failed.
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct sub_0000000140C43230_Result
{
    int nError;   // +0x00
};

// 0x0000000140C43230
void sub_0000000140C43230(void* pContext, const sub_0000000140C43230_Result* pResult)
{
    int nError = pResult->nError;
    if (nError)
        sub_0000000140BD1C10("BGSPresenceHelper", 4, "<>", 0, "Failed to set presence due to error %d", nError);
}
