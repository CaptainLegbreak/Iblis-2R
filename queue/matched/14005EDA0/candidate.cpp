#include <cstring>

struct sub_000000014005EDA0_Target
{
    void* pArg1;                            // 0x00
    void* pArg2;                            // 0x08
};


// 0x000000014005F000
void* sub_000000014005F000(void* pArg1, void* pArg2, const char* szText, void* pExtra, unsigned long long nLength);

// 0x000000014005EDA0
void* sub_000000014005EDA0(sub_000000014005EDA0_Target* pTarget, const char* szText, void* pExtra)
{
    return sub_000000014005F000(pTarget->pArg1, pTarget->pArg2, szText, pExtra, *szText ? strlen(szText) : 0);
}
