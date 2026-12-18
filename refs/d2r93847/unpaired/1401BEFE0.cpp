// 0x00000001401BEFE0  D2Client\src\UI\LootFilter.cpp
// D2R-only (loot filter). Adds an item type to the equipment or the misc item category filter, as the request says.
// The bodies of the two adders (0x1401BF090, 0x1401BF270) are written out here, with the type read into a local first.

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
    char _unk0x00[0x58];
    LootFilterTypeSet tEquipmentCategories;            // +0x58
    char _unk0x59[0xC0 - 0x59];
    LootFilterTypeSet tMiscItemCategories;             // +0xC0
};

LootFilterItemTypeRecord* sub_0000000140313E00_GetItemTypeRecord(unsigned char nTable, int nType);   // 0x0000000140313E00
void sub_000000014123B050_Log(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x000000014123B050

struct LootFilterCategoryRequest
{
    unsigned char nType;                               // +0x00
    char _unk0x01[0x08 - 0x01];
    bool bEquipment;                                   // +0x08
};

// 0x00000001401BEFE0
void sub_00000001401BEFE0_AddCategory(LootFilterRule* pRule, const LootFilterCategoryRequest* pRequest)
{
    unsigned char nType = pRequest->nType;
    if (pRequest->bEquipment)
    {
        LootFilterItemTypeRecord* pRecord = sub_0000000140313E00_GetItemTypeRecord(3, nType);
        if (pRecord && pRecord->bEquipment)
        {
            pRule->tEquipmentCategories.Insert(nType);
            return;
        }
#line 189 "D2Client\\src\\UI\\LootFilter.cpp"
        sub_000000014123B050_Log("LootFilterRule", 3, __FILE__, __LINE__, "Attempted to add non-equipment type to equipment category filter");
    }
    else
    {
        LootFilterItemTypeRecord* pRecord = sub_0000000140313E00_GetItemTypeRecord(3, nType);
        if (!pRecord || !pRecord->bEquipment)
        {
            pRule->tMiscItemCategories.Insert(nType);
            return;
        }
#line 226 "D2Client\\src\\UI\\LootFilter.cpp"
        sub_000000014123B050_Log("LootFilterRule", 3, __FILE__, __LINE__, "Attempted to add invalid type to misc item category filter");
    }
}
