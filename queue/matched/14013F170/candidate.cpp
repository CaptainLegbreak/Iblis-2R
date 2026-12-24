struct Inventory;
struct ItemLink { Inventory* inventory; };
struct ItemData { unsigned char reserved[160]; ItemLink link; };
struct Unit { int type; unsigned char reserved[8]; int nModeC; ItemData* data; };
struct Inventory { unsigned int signature; unsigned char reserved[60]; Unit* cursor; };
extern int g_PlayerIndex; // 0x0000000141DD2314
Unit* sub_000000014006B290(int); // 0x000000014006B290
void sub_000000014023DD50(Unit*); // 0x000000014023DD50
void sub_0000000140133D30(void* pNew);   // 0x0000000140133D30
void UNITS_ChangeAnimMode(Unit*,int); // 0x0000000140238380
void sub_00000001400A7280(Unit*); // 0x00000001400A7280
// non-original: named inline cursor accessor keeps the two null-return guards explicit.
static __forceinline Unit* GetCursor_14013F170(Inventory* pInventory) { if (!pInventory) return nullptr; if (pInventory->signature!=0x01020304) return nullptr; return pInventory->cursor; }
// 0x000000014013F170
void sub_000000014013F170(Unit* pUnit,Inventory* pInventory,int nMode)
{
 if (pUnit && pUnit->nModeC==4) {
  if (pInventory && pInventory->signature==0x01020304) {
   Unit* pItem=pInventory->cursor;
   if (pItem && pItem->type==4 && pItem->data) {
    ItemLink* pLink=&pItem->data->link;
    if (pLink) sub_000000014023DD50(pItem);
   }
  }
 }
 sub_0000000140133D30((void*)(GetCursor_14013F170(pInventory)));
 UNITS_ChangeAnimMode(pUnit,nMode);
 Unit* pPlayer=sub_000000014006B290(g_PlayerIndex);
 sub_00000001400A7280(pPlayer);
}

