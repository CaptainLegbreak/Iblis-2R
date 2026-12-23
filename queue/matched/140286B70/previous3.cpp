struct Unit { int nType; int nClass; int nId; };
struct Inventory { unsigned signature; char pad04[0x34]; int nItemId; };
struct Grid { char pad00[0x18]; Unit** slots; };
struct GridInfo;
extern GridInfo g_GridInfo; // 0x0000000141995918
struct Info;
Grid* sub_0000000140285100(Inventory* inventory,size_t index,const Info* info);   // 0x0000000140285100
int IsA(void*,int); // 0x0000000140273980
inline Unit* GetCandidate(Inventory* p,bool second){ if(p->signature!=0x1020304)return nullptr; auto grid=sub_0000000140285100(p, 0, (const Info*)&g_GridInfo); if(!grid)return nullptr; return grid->slots[second?5:4]; }
// Actual null-safe unit-id getter body, inlined by LTCG.
inline int GetId(Unit* p){if(!p)return -1;return p->nId;}
// Returns equipped qualifying item matching inventory's recorded id, preferring slot5 to slot4.
// 0x0000000140286B70
Unit* sub_0000000140286B70(Inventory* p){
 if(!p||p->signature!=0x1020304||p->nItemId==-1)return nullptr;
 auto item=GetCandidate(p,true);
 if(item&&IsA(item,45)&&GetId(item)==p->nItemId)return item;
 item=GetCandidate(p,false);
 if(item&&IsA(item,45)&&GetId(item)==p->nItemId)return item;
 return nullptr;
}
