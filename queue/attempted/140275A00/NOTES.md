
## 2r-lanes0709-esk (esk), 2026-12-16 20:08:05

Identified ITEMS_IsCharmUsable, Codex0062FF70.167B with11 differing bytes: first flag query's itemdata tempRCX/flagsECX vs originalRAX/EAX, then second query originalpointerRAX/flagsECX vs candidatepointerRAX/flagsEAX; rest calls, branches, stack args, return exact. RealCanBeEquipped inline int helper plus two null/type-aware maskedflag queries needed; direct combinedflag query or full ternary pointer getter158B fuses flags. Exact CodexGetItemDataByType consttype ternary and UnitType getter clone177B accidentally compile CMP ECX,ECX / JNE deadguard; not adopted. bool/int CanEquip, realpartial/full getter variants do not solve11B allocation. Retailrequirements has seventh stack int0 in addition classic six formal args. Sourcebelow; best.cpp should be167B11diff.

```cpp
struct ItemData {char pad00[0x18];unsigned flags;char pad1C[0x39];unsigned char page;};
struct Unit {int type;char pad04[0xc];ItemData* item;};
inline ItemData* GetItemData(Unit* item){return item&&item->type==4&&item->item?item->item:nullptr;}
inline ItemData* GetItemDataByType(Unit* item){if(item&&item->type==4)return item->item;return nullptr;}
inline unsigned ItemFlag(Unit* item,unsigned mask){auto data=GetItemDataByType(item);if(data)return data->flags&mask;return 0;}
inline int CanEquip(Unit* item){if(item)return !ItemFlag(item,0x100)&&!ItemFlag(item,0x4000);return false;}
int sub_0000000140273980(void*,int); // 0x0000000140273980
int sub_000000014026E900(Unit*,Unit*,int,int*,int*,int*,int); // 0x000000014026E900
// ITEMS_IsCharmUsable, Codex0062FF70, preserving real itemflag helpers.
// 0x0000000140275A00
int sub_0000000140275A00(Unit* item,Unit* player){if(!CanEquip(item))return 0;if(!sub_0000000140273980(item,13))return 0;auto data=GetItemData(item);if(!data)return 0;if(data->page!=0)return 0;if(sub_000000014026E900(item,player,0,nullptr,nullptr,nullptr,0))return 1;return 0;}

```
