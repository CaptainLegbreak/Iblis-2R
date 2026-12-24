// Complete primary CommonSkills4491 + supplied modern33AF30, all gameplay APIs opaque.
struct Unit;
struct StatList{char prefix[0x1C];int flags;char gap20[0x58];StatList*parent;char gap80[0x60];Unit*owner;};
struct ItemData{char gap0[0x18];unsigned flags;char gap1C[0x38];unsigned char body;};
struct Unit{unsigned type,classId;char gap8[8];ItemData*data;char gap18[0x70];StatList*stats;char gap90[0x12D];unsigned char version;};
struct Inventory{unsigned signature;};
struct Grid{char prefix[0x18];Unit**items;};
struct GridInfo;
extern GridInfo g_info; // 0x141995918
struct Record{char prefix[0x10F];unsigned char minimum,maximum;char gap111[5];short strength,dexterity;};
struct StatRecord;
StatRecord* StatRow(unsigned char,int); // 0x1400F94C0
int Total(StatList*,int,StatRecord*); // 0x140250F10
int ItemStat(Unit*,int,unsigned short); // 0x140254600
void Merge(Unit*,Unit*,int); // 0x140254D30
Record* ItemRow(unsigned char,unsigned); // 0x14025BCE0
int IsA(void*,int); // 0x140273980
Inventory* GetInventory(Unit*); // 0x14027D6D0
Grid* GetGrid(Inventory*,unsigned long long,const GridInfo*); // 0x140285100
Unit* Left(Inventory*); // 0x140286B70
__forceinline int Stat(Unit*u,int id){auto s=u->stats;if(!s)return 0;auto row=StatRow(u->version,id);if(!row)return 0;return Total(s,id<<16,row);}
__forceinline ItemData* DataByType(Unit*u){const int type=u?u->type:6;return (type==4&&u->data)?u->data:nullptr;}
__forceinline unsigned ItemFlag(Unit*u,unsigned mask){if(auto data=DataByType(u))return data->flags&mask;return 0;}
__forceinline int CanEquip(Unit*u){if(u)return !ItemFlag(u,0x100)&&!ItemFlag(u,0x4000);return 0;}
__forceinline Unit* Owner(Unit*u){if(!u)return nullptr;auto s=u->stats;if(!s)return nullptr;auto p=s->parent;if(!p)return nullptr;if(p->flags>=0)return nullptr;return p->owner;}
__forceinline Unit* Body(Inventory*i,int loc){if(!i||i->signature!=0x1020304||loc<0||loc>=13)return nullptr;auto g=GetGrid(i,0,&g_info);return g?g->items[loc]:nullptr;}
__forceinline unsigned char BodyLoc(Unit*u){if(u&&u->type==4&&u->data)return u->data->body;return 0;}
__forceinline unsigned short Strength(Unit*u){if(u&&u->type==4){auto r=ItemRow(u->version,u->classId);if(r&&r->strength!=1)return r->strength;}return 100;}
__forceinline unsigned short Dexterity(Unit*u){if(u&&u->type==4){auto r=ItemRow(u->version,u->classId);if(r&&r->dexterity!=1)return r->dexterity;}return 100;}
// Full actual ApplyRatio arithmetic, unsigned low32 products preserve original wrap semantics.
__forceinline int Ratio(int v,int m,int d){if(!d)return 0;if(v>0x100000){if((v>>4)<d)return (int)((long long)m*v/d);return (int)((unsigned)m*(unsigned)(v/d));}if(m>0x10000){if((m>>4)<d)return (int)((long long)m*v/d);return (int)((unsigned)v*(unsigned)(m/d));}return (int)((unsigned)m*(unsigned)v)/d;}
// 0x1402957C0
void sub_00000001402957C0(Unit*u,int*minimum,int*maximum,int*percent){if(!u)return;int kick=ItemStat(u,137,0);*minimum+=kick;*maximum+=kick;auto inventory=GetInventory(u);if(!inventory)return;auto left=Left(inventory);Unit*other=nullptr;if(left){int body=BodyLoc(left);other=Body(inventory,(body==4)+4);}if(IsA(left,45)&&CanEquip(left)&&Owner(left))Merge(u,left,0);else left=nullptr;if(other&&other!=left&&IsA(other,45)&&CanEquip(other)&&Owner(other))Merge(u,other,0);auto boots=Body(inventory,9);if(boots&&boots->type==4){auto row=ItemRow(boots->version,boots->classId);if(row){int min=kick+row->minimum;int max=kick+row->maximum;int bonus=0;int value=(short)Strength(boots);if(value)bonus+=Ratio(Stat(u,0),value,100);value=(short)Dexterity(boots);if(value)bonus+=Ratio(Stat(u,2),value,100);bonus+=Stat(u,25);if(bonus<=-90)bonus=-90;int p=Stat(u,17);if(min>=max)max=min;*percent+=p+bonus;*minimum+=min;*maximum+=max;}}if(left)Merge(u,left,1);}


