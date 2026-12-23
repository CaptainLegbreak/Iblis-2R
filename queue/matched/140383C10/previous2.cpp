// Non-original partial player skill and inventory prefix layouts.
struct Skill { short* data;char pad[0x3c];int level;};struct Skills{void* p;Skill* first;Skill* second;};struct Unit{unsigned type;char pad[0xfc];Skills* skills;};
void* GetPlayerData(Unit*); // 0x000000014027D6D0
struct Inventory{unsigned signature;};struct Grid{char pad[0x18];Unit** slots;};struct GridInfo;
extern GridInfo g_GridInfo; // 0x0000000141995918
struct Info;
Grid* sub_0000000140285100(Inventory* inventory,size_t index,const Info* info);   // 0x0000000140285100
void sub_0000000140383420(void*,Unit*,Unit*); // 0x0000000140383420
void sub_0000000140383A30(Unit*,int*); // 0x0000000140383A30
inline Unit* Candidate(Inventory* inv,int slot){if(inv->signature!=0x1020304)return nullptr;auto grid=sub_0000000140285100(inv, 0, (const Info*)&g_GridInfo);if(!grid)return nullptr;return grid->slots[slot];}
// 0x0000000140383C10
void sub_0000000140383C10(void* game,Unit* player){
 if(!player)return;if(player->type!=0)return;auto inventory=(Inventory*)GetPlayerData(player);if(!inventory)return;
 // Non-original pointer-bearing view of the four-field snapshot preserves retail non-buffer classification.
union Snapshot{struct{int id2,id1,level2,level1;};void* pointerView;} values;auto skills=player->skills;auto first=skills->first;if(first){values.level1=first->level;values.id1=*first->data;}else{values.level1=-1;values.id1=0;}
 auto second=skills->second;if(second){values.level2=second->level;values.id2=*second->data;}else{values.level2=-1;values.id2=0;}
 auto item=Candidate(inventory,4);if(item)sub_0000000140383420(game,player,item);
 item=Candidate(inventory,5);if(item)sub_0000000140383420(game,player,item);
 sub_0000000140383A30(player,(int*)&values);
}
