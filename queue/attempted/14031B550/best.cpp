// Non-original minimal item/player views; owner mode follows the real transformed-unit accessor.
struct ItemData{char p[0x54];unsigned char mode;};struct Unit{unsigned type;char p4[8];int mode;ItemData* data;char p18[0x28];void* transform;char p48[0x10];int transformedMode;};struct Game{char p[0x106];unsigned char version;};
void* sub_000000014027D6D0(Unit*); // 0x000000014027D6D0
// iblis: differs same unit prefix, real getter returns opaque inventory.
void sub_00000001402887C0(void*,Unit*); // 0x00000001402887C0
int sub_0000000140275A00(Unit*,Unit*); // 0x0000000140275A00
void sub_00000001403184B0(unsigned char,Unit*,Unit*,int); // 0x00000001403184B0
inline int Mode(Unit* unit){if(unit->type<=1&&unit->transform)return unit->transformedMode;return unit->mode;}
// 0x000000014031B550
void sub_000000014031B550(Game* game,Unit* owner,Unit* item){auto inventory=sub_000000014027D6D0(owner);if(!inventory)return;if(item&&item->type==4){auto data=item->data;if(!data){sub_00000001402887C0(inventory,item);goto nonnull;}if((unsigned char)(data->mode-11)<=1)return;}sub_00000001402887C0(inventory,item);if(item){nonnull:if(Mode(item)==1)goto send;if(Mode(item)!=0)return;}if(!sub_0000000140275A00(item,owner))return;send:sub_00000001403184B0(game->version,item,owner,1);}

