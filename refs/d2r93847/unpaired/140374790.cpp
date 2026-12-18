// 0x0000000140374790  Source/D2Common/Items/Items.cpp
// Reads the byte at +0x10 of an ItemTypes.txt record (D2MOO: nThrowable), 0 when there is no record.

struct D2ItemTypesTxt
{
    char _unk0x00[0x10];
    unsigned char nThrowable;                        // +0x10
};

D2ItemTypesTxt* DATATBLS_GetItemTypesTxtRecord(unsigned char nDataFlag, int nItemType); // 0x000000014036A4B0

// 0x0000000140374790
int sub_0000000140374790_GetItemTypeThrowable(unsigned char nDataFlag, int nItemType)
{
    D2ItemTypesTxt* pItemTypesTxtRecord = DATATBLS_GetItemTypesTxtRecord(nDataFlag, nItemType);
    if (!pItemTypesTxtRecord)
    {
        return 0;
    }

    return pItemTypesTxtRecord->nThrowable;
}
