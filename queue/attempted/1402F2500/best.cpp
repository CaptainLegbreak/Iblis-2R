struct Client {char pad[0x50c];int lastTick;};
struct Player {char pad[0xf0];Client* client;};
struct Unit_140281A90 {int nUnitType;char pad4[8];int mode;Player* player;char pad18[0x10c];unsigned flags;unsigned flags2;};
int sub_0000000140281A90(Unit_140281A90*,int,int); // 0x0000000140281A90
struct Game {char pad[0x170];int tick;};
inline bool Unavailable(Unit_140281A90* u){if(!u||u->flags&0x10000)return true;if(u->nUnitType==0)return u->mode==0||u->mode==17;if(u->nUnitType==1)return true;return (u->flags2&0x4000000)!=0;}
inline Client* GetClient(Unit_140281A90* u){if(u&&u->nUnitType==0)return u->player->client;return nullptr;}
// 0x00000001402F2500
int sub_00000001402F2500(Game* game,Unit_140281A90* u,int x,int y){if(Unavailable(u))return 2;auto client=GetClient(u);if(!client)return 2;int distance=sub_0000000140281A90(u,x,y);if(distance>45)return 2;if(game->tick<client->lastTick){if(distance>4)return 2;client->lastTick=game->tick;return 0;}return distance>15?1:0;}
