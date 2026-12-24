// Non-original observed object-data state and row prefixes.
struct Charges{char pad[8];unsigned char enabled;};struct ObjectData{char pad[0xe];short state;char gap[0x40];Charges charges;};struct Unit{int type,id;char p8[8];ObjectData* data;char tail[0x1a5];unsigned char version;};struct Record_1400C5F30{char aData[0x1cc];};
Record_1400C5F30* sub_00000001400C5F30(unsigned char,int); // 0x00000001400C5F30
int sub_000000014028D750(unsigned char,Unit*,void*,int,int,int); // 0x000000014028D750
inline Charges* GetCharges(Unit* unit){if(!unit||unit->type!=3)return nullptr;auto data=unit->data;if(!data||!data->charges.enabled)return nullptr;return &data->charges;}
inline int State(Unit* unit){if(unit->type==3&&unit->data)return unit->data->state;return 0;}
// 0x0000000140294080
int sub_0000000140294080(Unit* unit,void* context){if(!GetCharges(unit))return 0;auto record=sub_00000001400C5F30(unit->version,unit->id);if(!record)return 1;int state=State(unit);int count=sub_000000014028D750(unit->version,unit,context,*(int*)(record->aData+0x1c8),unit->id,state);if(count<=0)count=(unsigned char)record->aData[0x1b2];if(count<1)return 1;if(count>3)return 3;return count;}
