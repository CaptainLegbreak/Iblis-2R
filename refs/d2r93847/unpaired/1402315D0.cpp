// 0x00000001402315D0  D2Client\src\UI\ChronicleCommon.cpp
// D2R-only (Chronicle). Frees a client-side item made for display: first every item in its inventory, then the
// item itself unless it is of item type 0x4B. Each free is the unit teardown sequence (stats, then 0x14034BC00,
// 0x14036D620, then the unit memory).

struct D2UnitStrc;
struct D2InventoryStrc;

D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
D2UnitStrc* sub_0000000140388C10_GetFirstItem(D2InventoryStrc* pInventory);   // 0x0000000140388C10
D2UnitStrc* sub_000000014038AAB0_UnitIsItem(D2UnitStrc* pItem);   // 0x000000014038AAB0
D2UnitStrc* sub_000000014038ABA0_GetNextItem(D2UnitStrc* pItem);   // 0x000000014038ABA0
void sub_00000001402F40D0_FreeStats(D2UnitStrc* pUnit);   // 0x00000001402F40D0
void sub_000000014034BC00(D2UnitStrc* pUnit);   // 0x000000014034BC00
void sub_000000014036D620(D2UnitStrc* pUnit);   // 0x000000014036D620
void sub_0000000140349250_FreeUnit(D2UnitStrc* pUnit);   // 0x0000000140349250
int ITEMS_CheckItemTypeId(D2UnitStrc* pUnit, int nTargetType);   // 0x0000000140373890

// 0x00000001402315D0
void sub_00000001402315D0_FreeItem(void* pContext, D2UnitStrc* pItem)
{
#line 158 "D2Client\\src\\UI\\ChronicleCommon.cpp"
    D2InventoryStrc* pInventory = UNITS_GetInventory(pItem, __FILE__, __LINE__);
    if (pInventory)
    {
        D2UnitStrc* pEntry = sub_0000000140388C10_GetFirstItem(pInventory);
        while (pEntry)
        {
            D2UnitStrc* pChild = sub_000000014038AAB0_UnitIsItem(pEntry);
            if (!pChild)
            {
                break;
            }

            pEntry = sub_000000014038ABA0_GetNextItem(pEntry);
            sub_00000001402F40D0_FreeStats(pChild);
            sub_000000014034BC00(pChild);
            sub_000000014036D620(pChild);
            sub_0000000140349250_FreeUnit(pChild);
        }
    }

    if (!ITEMS_CheckItemTypeId(pItem, 0x4B))
    {
        sub_00000001402F40D0_FreeStats(pItem);
        sub_000000014034BC00(pItem);
        sub_000000014036D620(pItem);
        sub_0000000140349250_FreeUnit(pItem);
    }
}
