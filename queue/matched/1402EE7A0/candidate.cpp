#include "D2Assert.h"
struct Defaults_14027B070 {unsigned char online;unsigned char offline;};
struct Bits_140281330;
struct Quest {char pad[12];int initialized;Bits_140281330* bits;};
struct Game {char pad[0x104];unsigned char difficulty;unsigned char field105;unsigned char version;unsigned char field107;int online;char pad10c[0x14];int enabled;char pad124[0x20b4];Quest* quest;};
Defaults_14027B070* sub_000000014027B070(unsigned char,int); // 0x000000014027B070
int sub_0000000140281330(Bits_140281330*,int,int); // 0x0000000140281330
// The retail caller expands all three assertion-bearing flag reads through LTCG.
__forceinline int Flag(Quest* quest,int column){D2_ASSERT(quest->initialized);return sub_0000000140281330(quest->bits,40,column);}
// 0x00000001402EE7A0
bool sub_00000001402EE7A0(Game* game) {
 if(!game->enabled || game->version==1)return false;
 auto online=game->online;
 auto defaults=sub_000000014027B070(game->version,game->difficulty);
 if(!defaults)return false;
 if(online){if(!defaults->online)return false;}else if(!defaults->offline)return false;
 auto quest=game->quest;
 if(!quest || !quest->initialized)return false;
 if(Flag(game->quest,0) || Flag(game->quest,15) || Flag(game->quest,13))return true;
 return false;
}
