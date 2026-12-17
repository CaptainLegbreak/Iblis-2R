// Non-original stat-description/temporary-cache and unit item-data prefixes.
struct ItemData{char pad[0x18];int flags;};struct Unit{int type;char pad[0xc];ItemData* data;char tail[0x1a5];unsigned char version;};struct Record_1400F94C0{char aData[0x144];};struct Desc{char pad[0x14];unsigned char shift;char gap[0x3b];unsigned char operation,operationShift;unsigned short stat;};struct Cache{int value;unsigned char valid;};
Record_1400F94C0* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
extern unsigned g_0000000141EBE5EC; // 0x0000000141EBE5EC
Unit* sub_0000000140073B10(unsigned); // 0x0000000140073B10
int sub_0000000140254590(Unit*,int,unsigned short); // 0x0000000140254590
int sub_0000000140273980(Unit*,int); // 0x0000000140273980
// 0x000000014022CDB0
int sub_000000014022CDB0(Unit* unit,int stat,int value,Desc* desc,Cache* cache,bool skipShift){unsigned char version=unit?unit->version:0;if((unsigned char)(desc->operation-2)<=3){auto record=sub_00000001400F94C0(version,desc->stat);if(!record){value=0;goto finish;}int amount;if(unit&&unit->type==4&&unit->data&&unit->data->flags<0&&cache->valid)amount=cache->value;else{int key=desc->stat;auto owner=sub_0000000140073B10(g_0000000141EBE5EC);amount=sub_0000000140254590(owner,key,0);}amount>>=(unsigned char)record->aData[0x14];value=(value*amount)>>desc->operationShift;}if(!skipShift||desc->operation)value>>=desc->shift;if(stat==122&&unit&&unit->type==4&&sub_0000000140273980(unit,57))value+=50;finish:cache->valid=0;return value;}
