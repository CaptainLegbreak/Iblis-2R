struct LootFilterStringView
{
    const char* pData;                               // +0x00
    unsigned long long nLength;                      // +0x08
};

struct LootFilterString;

LootFilterStringView* sub_000000014141F2E0(void* pSource);   // 0x000000014141F2E0
void sub_0000000140080CF0_Assign(LootFilterString* pString, const char* pData, unsigned long long nLength);   // 0x0000000140080CF0

// 0x00000001413C01D0
void sub_00000001413C01D0(char* pSelf, LootFilterString* pString)
{
    LootFilterStringView* pView = sub_000000014141F2E0(pSelf + 0x18);
    sub_0000000140080CF0_Assign(pString, pView->pData, pView->nLength);
}
