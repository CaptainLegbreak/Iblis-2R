// 0x00000001401BF270  D2Client\src\UI\LootFilter.cpp
// D2R-only (loot filter). Adds a non-equipment item type to the rule's misc category filter (+0xC0); any other type is logged instead.

struct LootFilterInsertResult
{
    void* p0;
    void* p1;
    void* p2;
    void* p3;
};

struct LootFilterTypeSet
{
    LootFilterInsertResult Insert(const unsigned char& nType);   // 0x00000001401BE760
};

struct LootFilterItemTypeRecord
{
    char _unk0x00[0x08];
    unsigned char bEquipment;                          // +0x08
};

struct LootFilterRule
{
    char _unk0x00[0xC0];
    LootFilterTypeSet tMiscItemCategories;                              // +0xC0
};

LootFilterItemTypeRecord* sub_0000000140313E00_GetItemTypeRecord(unsigned char nTable, int nType);   // 0x0000000140313E00
void sub_000000014123B050_Log(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x000000014123B050

// 0x00000001401BF270
void sub_00000001401BF270_AddMiscItemCategory(LootFilterRule* pRule, unsigned char nType)
{
    LootFilterItemTypeRecord* pRecord = sub_0000000140313E00_GetItemTypeRecord(3, nType);
    if (pRecord && pRecord->bEquipment)
    {
#line 226 "D2Client\\src\\UI\\LootFilter.cpp"
        sub_000000014123B050_Log("LootFilterRule", 3, __FILE__, __LINE__, "Attempted to add invalid type to misc item category filter");
        return;
    }

    pRule->tMiscItemCategories.Insert(nType);
}
