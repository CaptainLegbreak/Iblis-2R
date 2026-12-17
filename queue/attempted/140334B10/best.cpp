struct Record14029FB60 { char pad[0x20]; short normal[3]; short alternate[3]; };
Record14029FB60* sub_000000014029FB60(unsigned char,int); // 0x000000014029FB60
struct Item { char pad[0x2f0]; unsigned char active; };
struct Entry { int id; char rest[12]; };
struct Game {char pad0[0x106];unsigned char version;char pad1[0x1d0-0x107];Item* items[1];};
struct Lists {char pad[0x5820];Entry* data;unsigned long long size;};
void sub_0000000140334BE0(Game*,int,unsigned char,int); // 0x0000000140334BE0
inline bool Contains(Game* game,int id) {
 auto lists=reinterpret_cast<Lists*>(game);
 for(auto p=lists->data,end=p+lists->size;p!=end;++p) if(p->id==id) return true;
 return false;
}
inline unsigned char IsEnabled(Game* game,int id) {
 auto item=game->items[id];
 if(!item)return 0;
 auto contains=Contains(game,id);
 if(contains!=item->active) contains=0;
 return contains;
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
