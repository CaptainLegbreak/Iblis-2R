struct Inventory{unsigned signature;char pad[0x34];int nItemId;char pad2[4];void* cursor;};
struct ItemData{char pad[0x18];unsigned flags;char pad2[0x38];unsigned char body;};
struct Unit{int type;int kind;int id;char pad[4];ItemData* data;};
struct Grid{char pad[0x18];Unit** slots;};struct GridInfo;
extern GridInfo g_GridInfo; // 0x1418A6950
struct Info;
Grid* INVENTORY_GetGrid(Inventory* inventory,size_t index,const Info* info);   // 0x000000014023E110
inline Unit* Candidate(Inventory* inventory,int slot){if(inventory->signature!=0x1020304)return nullptr;auto grid=INVENTORY_GetGrid(inventory, 0, (const Info*)&g_GridInfo);if(!grid)return nullptr;return grid->slots[slot];}
int sub_000000014022D3B0(Unit*,Unit*,unsigned char); // 0x14022D3B0
// 0x140241B30
int sub_0000000140241B30(Unit* player,Inventory* inventory,unsigned char mode){if(!inventory)return 0;auto left=Candidate(inventory,5);auto right=Candidate(inventory,4);if(left&&right){int a=sub_000000014022D3B0(player,left,mode);int b=sub_000000014022D3B0(player,right,mode);if(a==3||b==3)goto One;if(a==2||b==2)return 2;goto One;}if(!left&&!right)return 0;int result=sub_000000014022D3B0(player,left?left:right,mode);if(result==2||result==3)return 2;One:return 1;}
