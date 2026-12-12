struct sub_000000014005EEF0_Target
{
    void* pArg1;                            // 0x00
    void* pArg2;                            // 0x08
};

extern "C" unsigned long long strlen(const char* szText);
#pragma intrinsic(strlen)

// 0x000000014005F220
void* sub_000000014005F220(void* pArg1, void* pArg2, const char* szText, void* pExtra, unsigned long long nLength);

// 0x000000014005EEF0
void* sub_000000014005EEF0(sub_000000014005EEF0_Target* pTarget, const char* szText, void* pExtra)
{
    return sub_000000014005F220(pTarget->pArg1, pTarget->pArg2, szText, pExtra, *szText ? strlen(szText) : 0);
}
