// 0x0000000140419130  Source/D2Game/Player/PlrMsgCheats.cpp
// D2R-only (cheats): reports any missing inventory graphic of an item: for its Items.txt flippy, inventory, set and
// unique inventory files (in that order, each when named), checks data\global\items\<name>.dc6 exists (0x1409FFFB0)
// and logs "Couldn't find file <name>!" (0x1409E5850) when it does not.
struct D2UnitStrc;

struct D2ItemsTxt
{
    char szFlippyFile[0x20];                         // +0x00
    char szInvFile[0x20];                            // +0x20
    char szUniqueInvFile[0x20];                      // +0x40
    char szSetInvFile[0x20];                         // +0x60
};

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine); // 0x0000000140349860
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);   // 0x0000000140314110
int sub_00000001400F4E00(char* szDest, const char* szFormat, ...);   // 0x00000001400F4E00
bool sub_00000001409FFFB0(const char* szPath);   // 0x00000001409FFFB0
void sub_00000001409E5850(const char* szFormat, ...);   // 0x00000001409E5850

__forceinline void PLRMSGCHEATS_CheckItemGraphic(const char* szName)
{
    if (szName[0])
    {
        char szPath[0x110];
        sub_00000001400F4E00(szPath, "%s\\%s%s", "data\\global\\items", szName, ".dc6");
        if (!sub_00000001409FFFB0(szPath))
        {
            sub_00000001409E5850("Couldn't find file %s!\n", szName);
        }
    }
}

// 0x0000000140419130
void sub_0000000140419130(D2UnitStrc* pItem)
{
#line 1649 "D2Game\\src\\Player\\PlrMsgCheats.cpp"
    const int nItemId = UNITS_GetUnitClassId(pItem, __FILE__, __LINE__);
    const unsigned char nDataSet = UNITS_GetDataSet(pItem);
    D2ItemsTxt* pItemsTxtRecord = DATATBLS_GetItemsTxtRecord(nDataSet, nItemId);
    PLRMSGCHEATS_CheckItemGraphic(pItemsTxtRecord->szFlippyFile);
    PLRMSGCHEATS_CheckItemGraphic(pItemsTxtRecord->szInvFile);
    PLRMSGCHEATS_CheckItemGraphic(pItemsTxtRecord->szSetInvFile);
    PLRMSGCHEATS_CheckItemGraphic(pItemsTxtRecord->szUniqueInvFile);
}
