struct D2ItemsTxt;
struct LootFilterItemTypeRecord;

unsigned char sub_0000000140372D70(unsigned char nTable, const D2ItemsTxt* pItemsTxtRecord);   // 0x0000000140372D70
LootFilterItemTypeRecord* sub_0000000140313E00_GetItemTypeRecord(unsigned char nTable, int nType);   // 0x0000000140313E00

// 0x0000000140372E80
LootFilterItemTypeRecord* sub_0000000140372E80(unsigned char nTable, const D2ItemsTxt* pItemsTxtRecord)
{
    return sub_0000000140313E00_GetItemTypeRecord(nTable, sub_0000000140372D70(nTable, pItemsTxtRecord));
}
