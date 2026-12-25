// Adapted from Iblis-Codex ITEMS_GetMaxSockets0062BC20; thresholds moved into the type record in D2R.
#include "D2Assert.h"
struct ItemData {char pad[0x38];int level;};
struct Unit {int type;int classId;char pad8[8];ItemData* data;char pad18[0x1a5];unsigned char tableIndex;};
struct Record_140214DE0 {char pad[0x12e];short itemType;char pad130[0x18];unsigned char sockets;};
struct Record_140226B90 {char pad[0x18];unsigned char max1,max25,max40,low,high;};
Record_140214DE0* sub_0000000140214DE0(unsigned char,unsigned int); // 0x0000000140214DE0
Record_140226B90* sub_0000000140226B90(unsigned char,int); // 0x0000000140226B90
inline int GetItemType(Unit* item) {auto record=sub_0000000140214DE0(item->tableIndex,item->classId);D2_ASSERT(record);return record->itemType;}
inline unsigned char Sockets(Unit* item) {auto record=sub_0000000140214DE0(item->tableIndex,item->classId);if(!record)return 0;return record->sockets;}
inline int Level(Unit* item) {if(item && item->type==4 && item->data){auto data=item->data;if(data->level<1)data->level=1;return data->level;}return 1;}
// 0x000000014022BC50
unsigned char sub_000000014022BC50(Unit* item) {
 if(item && item->type==4) {
  auto type=sub_0000000140226B90(item->tableIndex,GetItemType(item));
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
