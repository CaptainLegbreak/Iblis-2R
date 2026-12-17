// Reconstructed from actual D2MOO D2GAME_CreateItemUnit_6FC501A0, Items.cpp.
// Non-original partial x64 item-drop layout: extended trailing data remains opaque.
struct Unit{unsigned type;char p[0xc];void* item;};struct Game{char p[0x128];unsigned short format;};
struct Drop{Unit* unit;void* seed;Game* game;int level;unsigned unknown;int id,spawn,x,y;void* room;unsigned short init,format;int force,quality,quantity,minDur,maxDur,itemIndex;unsigned flags1,seedValue,itemSeed;char trailing[0x60];unsigned flags2;unsigned tail;};
Unit* sub_000000014032B9C0(Game*,Drop*,int); // 0x000000014032B9C0
int sub_000000014032D690(Unit*,int); // 0x000000014032D690
// 0x000000014032D130
Unit* sub_000000014032D130(Unit* player,int id,Game* game,int spawn,int quality,int noSockets,int noEthereal,int level,int useSeed,int seed,int itemSeed){
 level=level>0?level:1;
 Drop drop={};drop.spawn=spawn;drop.id=id;drop.format=game->format;drop.quality=quality;drop.unit=player;drop.seed=nullptr;drop.game=game;drop.x=0;drop.y=0;drop.room=nullptr;drop.init=1;
 drop.flags2|=2|(noSockets?8:0);
 if(level==-1)drop.level=sub_000000014032D690(player,0);else drop.level=level;
 drop.level=drop.level>0?drop.level:1;
 auto item=sub_000000014032B9C0(game,&drop,0);
 if(item&&item->type==4&&item->item)*(unsigned*)((char*)item->item+0x18)|=0x10;
 return item;
}
