// 0x000000014030E480  D2Common\src\DataTbls\DataTbls.cpp
// From Iblis-Codex's DATATBLS_GetItemDebugName (1.14d 0x00611FE0). D2R passes the data set
// through and formats with a bounded printf, so the terminator store is gone.
struct D2ItemsTxt
{
    unsigned char unk0x00[0xFC];
    unsigned short wNameStr;
};

D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);  // 0x0000000140314110
// Call redirected by D2RLoader to D2RCore GetNamespacedStringById; original callee unknown.
const unsigned short* D2LANG_GetStringById_Unknown(unsigned short nStringId);
void sub_0000000141227840(char* szDest, unsigned long long nCount, const unsigned short* pSource);   // 0x0000000141227840
int sub_0000000140080DA0(char* szDest, unsigned long long nCount, const char* szFormat, ...);    // 0x0000000140080DA0

// 0x000000014030E480
void DATATBLS_GetItemDebugName(unsigned char nDataFlag, char* szBuffer, int nLength, int nItemId)
{
    D2ItemsTxt* pRecord = DATATBLS_GetItemsTxtRecord(nDataFlag, nItemId);
    if (pRecord && pRecord->wNameStr != 0x1506)
    {
        const unsigned short* pName = D2LANG_GetStringById_Unknown(pRecord->wNameStr);
        sub_0000000141227840(szBuffer, nLength, pName);
        return;
    }

    if (nLength > 0)
    {
        sub_0000000140080DA0(szBuffer, nLength, "item %d", nItemId);
    }
}
