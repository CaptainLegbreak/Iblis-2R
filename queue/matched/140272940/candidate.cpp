// Adapted from Iblis-Codex ITEMS_GetMaxSockets0062BC20; thresholds moved into the type record in D2R.
struct ItemData {char pad[0x38];int level;};
struct Unit {int type;int classId;char pad8[8];ItemData* data;char pad18[0x1a5];unsigned char tableIndex;};
struct Record_14025BCE0 {char pad[0x12e];short itemType;char pad130[0x18];unsigned char sockets;};
struct Record_14026DAD0 {char pad[0x18];unsigned char max1,max25,max40,low,high;};
Record_14025BCE0* sub_000000014025BCE0(unsigned char,unsigned int); // 0x000000014025BCE0
Record_14026DAD0* sub_000000014026DAD0(unsigned char,int); // 0x000000014026DAD0
inline int GetItemType(Unit* item) {auto record=sub_000000014025BCE0(item->tableIndex,item->classId);int type=-1;if(record)type=record->itemType;return type;}
inline unsigned char Sockets(Unit* item) {auto record=sub_000000014025BCE0(item->tableIndex,item->classId);if(!record)return 0;return record->sockets;}
inline int Level(Unit* item) {if(item && item->type==4 && item->data){auto data=item->data;if(data->level<1)data->level=1;return data->level;}return 1;}
// 0x0000000140272940
unsigned char sub_0000000140272940(Unit* item) {
 if(item && item->type==4) {
  auto type=sub_000000014026DAD0(item->tableIndex,GetItemType(item));
  if(!type)return 0;
  unsigned char sockets=Sockets(item);
  unsigned level=Level(item);
  unsigned char typeSockets;
  if(level<=type->low)typeSockets=type->max1;
  else if(level<=type->high)typeSockets=type->max25;
  else typeSockets=type->max40;
  if(sockets>=typeSockets)sockets=typeSockets;
  return static_cast<unsigned char>(sockets);
 }
 return 0;
}
