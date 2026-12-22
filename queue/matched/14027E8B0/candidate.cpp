#include "D2Assert.h"
// Iblis-Codex UNITS_GetCollisionMask006209D0; D2R field offsets from this unit.
struct ObjectRecord {char pad0[0xfa];unsigned char door;unsigned char blocksVis;char padfc[0x2b];unsigned char subClass;char pad128[0x39];unsigned char blockMissile;};
struct ObjectData {ObjectRecord* record;};
struct Path {char pad[0x60];int mask;};
struct Unit {int type;char pad4[0xc];ObjectData* object;char pad18[0x20];Path* path;};
inline int Footprint(Path* path){if(!path)return 0xffff;return path->mask;}
// 0x000000014027E8B0
int UNITS_GetCollisionMask(Unit* unit) {
 D2_ASSERT(unit);
 switch(unit->type) {
 case 2:
  if(unit->object->record->door) {
   if(unit->object->record->blocksVis)return 0x806;
   else if(unit->object->record->blockMissile)return 0x804;
   else return 0x400;
  } else {
   if(unit->object->record->subClass&4)return 0x8000;
   else if(unit->object->record->blockMissile)return 0x404;
   else return 0x400;
  }
 case 4:return 0x200;
 case 5:return 1;
 default:return Footprint(unit->path);
 }
}
