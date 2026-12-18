struct D2ItemsTxt;

D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);   // 0x0000000140314110
unsigned char sub_0000000140372D70(unsigned char nTable, const D2ItemsTxt* pItemsTxtRecord);   // 0x0000000140372D70

// 0x0000000140372E60
unsigned char sub_0000000140372E60(unsigned char nTable, int nItemId)
{
    return sub_0000000140372D70(nTable, DATATBLS_GetItemsTxtRecord(nTable, nItemId));
}
