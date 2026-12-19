// Non-original minimal player/client and minion-owner record prefixes.
struct Owner{char pad[0x60];void* active;int id,type;};struct MonsterData{char pad[0x38];Owner* owner;};struct D2UnitStrc{unsigned type;char p4[4];int id;char pC[4];MonsterData* data;char p18[0xc0];void* client;};struct D2GameStrc{char pad[0x106];unsigned char version;};struct Record_1401B7560{char aData[0x2ec];};
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
// iblis: differs actual submitted06CD90 definition returns Record_1401B7560*; old opaque declarations returnvoid*.
D2UnitStrc* sub_00000001403772D0(D2GameStrc*,int,int); // 0x00000001403772D0
// iblis: differs actual submitted3772D0 generic hash lookup returns D2UnitStrc*, proven by full submitted definition; old void declaration loses return.
unsigned short sub_000000014037E960(void*,D2UnitStrc*); // 0x000000014037E960
inline Owner* MinionOwner(D2UnitStrc* unit){if(unit->type!=1)return nullptr;auto data=unit->data;if(data)return data->owner;return nullptr;}
// 0x0000000140379CF0
int sub_0000000140379CF0(D2GameStrc* game,D2UnitStrc* player,D2UnitStrc* target,int id){if(!player||!target||player->type!=0||target->type>1)return 0;int type=target->type;auto record=sub_000000014006CD90(game->version,id);if(!record||!(record->aData[0x27]&4))return 0;int guid=target->id;if(type==1){if(target->type!=1)return 0;auto owner=MinionOwner(target);if(!owner->active)return 0;guid=owner->id;type=owner->type;if(guid==-1||type!=0)return 0;}if(!player->client||player->type!=0)return 0;auto first=sub_000000014037E960(player->client,player);if(first==65535)return 0;auto other=sub_00000001403772D0(game,type,guid);if(!other||!other->client||other->type!=0)return 0;auto second=sub_000000014037E960(other->client,other);if(first!=second)return 0;return 1;}
