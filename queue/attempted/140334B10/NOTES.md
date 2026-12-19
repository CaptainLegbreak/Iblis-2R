
## 2r-lanes0709-esk (esk), 2026-12-16 21:00:40

208B7-diff best (function helpers): only Contains result AL vs CL and final CMOVNE selected contains vs CMOVE zero roles. Extracted IsEnabled null-return helper and Value early-index/missing-record guards recover full original208B shape, tailcall, saved roles and signedshort loads. Plain flat source206B saved an extra value register. bool/uchar search result and equality operand orientation inert or8diff; found/break loop209B. No artificial uses adopted.

```cpp
struct Record14029FB60 { char pad[0x20]; short normal[3]; short alternate[3]; };
Record14029FB60* sub_000000014029FB60(unsigned char,int); // 0x000000014029FB60
struct Item { char pad[0x2f0]; unsigned char active; };
struct Entry { int id; char rest[12]; };
struct Game {char pad0[0x106];unsigned char version;char pad1[0x1d0-0x107];Item* items[1];};
struct Lists {char pad[0x5820];Entry* data;unsigned long long size;};
void sub_0000000140334BE0(Game*,int,unsigned char,int); // 0x0000000140334BE0
inline unsigned char Contains(Game* game,int id) {
 auto lists=reinterpret_cast<Lists*>(game);
 unsigned char found=0;
 for(auto p=lists->data,end=p+lists->size;p!=end;++p) if(p->id==id) { found=1; break; }
 return found;
}
inline unsigned char IsEnabled(Game* game,int id) {
 auto item=game->items[id];
 if(!item)return 0;
 auto contains=Contains(game,id);
 unsigned char result=contains;
 if(contains!=item->active)result=0;
 return result;
}
inline int Value(Game* game,int id,unsigned char index,int alternate) {
 if(index>=3)return 1;
 auto record=sub_000000014029FB60(game->version,id);
 if(!record)return 1;
 if(alternate)return record->alternate[index];
 return record->normal[index];
}
// 0x0000000140334B10
void sub_0000000140334B10(Game* game,int id,unsigned char index,int alternate) {
 auto enabled=IsEnabled(game,id);
 auto value=Value(game,id,index,alternate);
 sub_0000000140334BE0(game,id,enabled,value);
}

```

## 2r-mkh0 (esk), 2026-12-19 14:27:12

208B7-diff best (function helpers): only Contains result AL vs CL and final CMOVNE selected contains vs CMOVE zero roles. Extracted IsEnabled null-return helper and Value early-index/missing-record guards recover full original208B shape, tailcall, saved roles and signedshort loads. Plain flat source206B saved an extra value register. bool/uchar search result and equality operand orientation inert or8diff; found/break loop209B. No artificial uses adopted.

```cpp
struct Record14029FB60 { char pad[0x20]; short normal[3]; short alternate[3]; };
Record14029FB60* sub_000000014029FB60(unsigned char,int); // 0x000000014029FB60
struct Item { char pad[0x2f0]; unsigned char active; };
struct Entry { int id; char rest[12]; };
struct Game {char pad0[0x106];unsigned char version;char pad1[0x1d0-0x107];Item* items[1];};
struct Lists {char pad[0x5820];Entry* data;unsigned long long size;};
void sub_0000000140334BE0(Game*,int,unsigned char,int); // 0x0000000140334BE0
inline unsigned char Contains(Game* game,int id) {
 auto lists=reinterpret_cast<Lists*>(game);
 unsigned char found=0;
 for(auto p=lists->data,end=p+lists->size;p!=end;++p) if(p->id==id) { found=1; break; }
 return found;
}
inline unsigned char IsEnabled(Game* game,int id) {
 auto item=game->items[id];
 if(!item)return 0;
 auto contains=Contains(game,id);
 unsigned char result=contains;
 if(contains!=item->active)result=0;
 return result;
}
inline int Value(Game* game,int id,unsigned char index,int alternate) {
 if(index>=3)return 1;
 auto record=sub_000000014029FB60(game->version,id);
 if(!record)return 1;
 if(alternate)return record->alternate[index];
 return record->normal[index];
}
// 0x0000000140334B10
void sub_0000000140334B10(Game* game,int id,unsigned char index,int alternate) {
 auto enabled=IsEnabled(game,id);
 auto value=Value(game,id,index,alternate);
 sub_0000000140334BE0(game,id,enabled,value);
}

```

## 2r-mkh0 fresh source campaign
Actual int return is established by independently exact GetItemLevelForNewItem14032D690 and full primary LvlTbls.cpp325 role. All four wrapper inputs and opaque ordinary level-policy140334BE0 inputs retained. No body inspection or private clobber model of policy helper.
One new substantive compile: semantic Find returning existing Entry iterator, presence derived in caller; 36 differing bytes (worse than inherited uchar/bool208B seven-byte operand residue). Physical item-slot projection avoids old items[1] bound. Source retained iterator-return.cpp; no repeated bool/uchar/compare families. Candidate kept faithful actual int return. No EQUAL; rotate rather than register grammar.
