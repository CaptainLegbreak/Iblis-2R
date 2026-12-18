// 0x00000001401BF100  D2Client\src\UI\LootFilter.cpp
// D2R-only (loot filter). Adds an item code to the rule's equipment code filter (+0x78), after checking that the code is
// a known item (0x140313EF0 gives -1 for an unknown one); an unknown code is logged instead.

// The set's insert returns an iterator and a flag by value; nobody uses them.
struct LootFilterInsertResult
{
    void* p0;
    void* p1;
    void* p2;
    void* p3;
};

struct LootFilterCodeSet
{
    LootFilterInsertResult Insert(const int& nCode);   // 0x00000001401BE280
};

struct LootFilterRule
{
    char _unk0x00[0x78];
    LootFilterCodeSet tEquipmentCodes;                              // +0x78
};

int DATATBLS_GetItemIndexFromCode(unsigned char nTable, int nCode);   // 0x0000000140313EF0
void sub_000000014123B050_Log(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x000000014123B050

// 0x00000001401BF100
void sub_00000001401BF100_AddEquipmentCode(LootFilterRule* pRule, int nCode)
{
    if (DATATBLS_GetItemIndexFromCode(3, nCode) != -1)
    {
        pRule->tEquipmentCodes.Insert(nCode);
        return;
    }

#line 201 "D2Client\\src\\UI\\LootFilter.cpp"
    sub_000000014123B050_Log("LootFilterRule", 3, __FILE__, __LINE__, "Attempted to add an invalid item code to equipment code filter");
}
