// Full supported unpaired42DCA0 +primaryPlrModes694, ordinary run-stamina gameplay.
struct StatList;struct StatRecord;struct Record_1400DD5D0;struct Unit{int type,cls;char u8[0x80];StatList*stats;char u90[0x12d];unsigned char version;};struct Game{char u0[0x106];unsigned char version;};
enum LevelId:int{Rogue=1,Lut=40,Kurast=75,Fortress=103,Harrogath=109};struct Level{char u0[0x1f8];LevelId id;inline int IsTown()const;};struct RoomEx{char u0[0x90];Level*level;};struct Room{char u0[0x18];RoomEx*ex;};struct CharStats{char u0[0x3e];unsigned char runDrain;};struct Item{char u0[0xe0];int speed;};
struct Inventory{unsigned signature;};struct ItemHolder{char u0[0x18];Unit*unit;};struct InventoryEntry{char u0[0x18];ItemHolder*holder;};
Room* UNITS_GetRoom(Unit*); // 0x140237CA0
// iblis: differs same physical Unit/Room aliases.
CharStats* GetCharStats(unsigned char,int); // 0x14006E750
// iblis: differs actual CharStatsD4 record prefix RunDrain3E.
Inventory* GetInventory(Unit*); // 0x140236970
// iblis: differs actual Inventory pointer result of source-known weak inventory accessor, same opaque ABI.
extern char torsoKey; // 0x00000001418A6950
InventoryEntry* LookupInventory(Inventory*,unsigned,const void*); // 0x14023E110
// Actual modern ordinary inventory selector takes index0+source-known torso lookup key; returned entry/holder views model only observed18/18 links, no unknown callee body.
Item* GetItem(unsigned char,int); // 0x140214DE0
// iblis: differs actual item record SpeedDWORD atE0 prefix.
int Bonus(Unit*,int,unsigned short); // 0x14020E7C0
// iblis: differs actual Unit pointer alias of source-known stat getter.
void Add(Unit*,int,int); // 0x14020E6B0
void Set(Unit*,int,int,unsigned short); // 0x14020E5D0
// iblis: differs actual Unit pointer alias, genuine fourthushort definition retained.
Record_1400DD5D0* GetStatRecord(unsigned char,int); // 0x1400DD5D0
int GetTotal(StatList*,int,StatRecord*); // 0x14020BB70
inline int Value(Unit*u,int stat,unsigned short layer){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto row=GetStatRecord(u->version,stat);if(!row)return 0;return GetTotal(list,(stat<<16)+layer,(StatRecord*)row);}
// Non-original meaningful level member predicate over the actual source-known town identifiers.
inline int Level::IsTown()const{switch(id){case Rogue:case Lut:case Kurast:case Fortress:case Harrogath:return 1;default:return 0;}}
inline int Town(Room*r){if(!r)return 0;return r->ex->level->IsTown();}
inline Unit* Torso(Inventory*i){if(i->signature!=0x1020304)return nullptr;auto entry=LookupInventory(i,0,&torsoKey);if(!entry)return nullptr;return entry->holder->unit;}
// 0x0000000140334EC0
int PLRMODE_DrainRunStamina(Game*g,Unit*u){if(!u)return 0;if(Town(UNITS_GetRoom(u)))return 1;auto character=GetCharStats(g->version,u->cls);if(!character)return 0;int lost=2*character->runDrain;auto inventory=GetInventory(u);if(!inventory)return 0;auto armor=Torso(inventory);if(armor){auto row=GetItem(g->version,armor->cls);if(row)lost*=row->speed/10+1;}int pct=Bonus(u,154,0);if(pct)lost+=pct*lost/-100;if(lost<1)lost=1;Add(u,10,-lost);if(Value(u,10,0)>0)return 1;Set(u,10,0,0);return 0;}
