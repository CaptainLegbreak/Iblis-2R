struct Inventory{unsigned signature;char pad[0x34];int nItemId;char pad2[4];void* cursor;};
struct ItemData{char pad[0x18];unsigned flags;char pad2[0x38];unsigned char body;};
struct Unit{int type;int kind;int id;char pad[4];ItemData* data;};
struct Grid{char pad[0x18];Unit** slots;};struct GridInfo;
extern GridInfo g_GridInfo; // 0x141995918
struct Info;
Grid* sub_0000000140285100(Inventory* inventory,size_t index,const Info* info);   // 0x0000000140285100
inline Unit* Candidate(Inventory* inventory,int slot){if(inventory->signature!=0x1020304)return nullptr;auto grid=sub_0000000140285100(inventory, 0, (const Info*)&g_GridInfo);if(!grid)return nullptr;return grid->slots[slot];}
int sub_0000000140273FC0(Unit*,Unit*,unsigned char); // 0x140273FC0
// 0x140288A60
int sub_0000000140288A60(Unit* player,Inventory* inventory,unsigned char mode){if(!inventory)return 0;auto left=Candidate(inventory,5);auto right=Candidate(inventory,4);if(left&&right){int a=sub_0000000140273FC0(player,left,mode);int b=sub_0000000140273FC0(player,right,mode);if(a==3||b==3)goto One;if(a==2||b==2)return 2;goto One;}if(!left&&!right)return 0;int result=sub_0000000140273FC0(player,left?left:right,mode);if(result==2||result==3)return 2;One:return 1;}
