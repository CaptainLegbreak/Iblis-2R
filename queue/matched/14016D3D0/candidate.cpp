struct Inventory;
struct ItemLink { Inventory* inventory; };
struct ItemData { unsigned char reserved[160]; ItemLink link; };
struct Unit { int type; unsigned char reserved[8]; int nModeC; ItemData* data; };
struct Inventory { unsigned int signature; unsigned char reserved[60]; Unit* cursor; };
extern int g_PlayerIndex; // 0x0000000141EBE5EC
Unit* sub_0000000140073B10(int); // 0x0000000140073B10
void sub_0000000140284D40(Unit*); // 0x0000000140284D40
void sub_000000014015F290(void* pNew);   // 0x000000014015F290
void UNITS_ChangeAnimMode(Unit*,int); // 0x000000014027F320
void sub_00000001400BE470(Unit*); // 0x00000001400BE470
// non-original: named inline cursor accessor keeps the two null-return guards explicit.
static __forceinline Unit* GetCursor_14016D3D0(Inventory* pInventory) { if (!pInventory) return nullptr; if (pInventory->signature!=0x01020304) return nullptr; return pInventory->cursor; }
// 0x000000014016D3D0
void sub_000000014016D3D0(Unit* pUnit,Inventory* pInventory,int nMode)
{
 if (pUnit && pUnit->nModeC==4) {
  if (pInventory && pInventory->signature==0x01020304) {
   Unit* pItem=pInventory->cursor;
   if (pItem && pItem->type==4 && pItem->data) {
    ItemLink* pLink=&pItem->data->link;
    if (pLink) sub_0000000140284D40(pItem);
   }
  }
 }
 sub_000000014015F290((void*)(GetCursor_14016D3D0(pInventory)));
 UNITS_ChangeAnimMode(pUnit,nMode);
 Unit* pPlayer=sub_0000000140073B10(g_PlayerIndex);
 sub_00000001400BE470(pPlayer);
}

