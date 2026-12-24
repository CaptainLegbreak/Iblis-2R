#include "D2Assert.h"
#include <string.h>
using U64=unsigned long long;
struct Record_1400670E0{char aData[0x1fc];};
Record_1400670E0*sub_00000001400670E0(unsigned char,int); // 0x00000001400670E0
struct Record14029FB60{char data[0x194];};
Record14029FB60*sub_0000000140257E10(unsigned char,int); // 0x0000000140257E10
struct D2DataTablesStrc{char prefix[0xf90];Record_1400670E0*pRecords_1368;U64 nRecords_1368;};
struct D2DataTablesSlotStrc{D2DataTablesStrc*pDataTables;void*pUnused;};
extern D2DataTablesSlotStrc g_0000000141D259C0[4]; // 0x0000000141D259C0
struct Level{char prefix[0x1f8];int id;};struct RoomEx{char prefix[0x90];Level*level;};struct Room{char prefix[0x18];RoomEx*ex;};
template<class T>inline T Read(const char*at){T value;memcpy(&value,at,sizeof value);return value;}
inline int BaseId(unsigned char version,int id){auto record=sub_00000001400670E0(version,id);int result=id;if(record)result=Read<short>(record->aData+0x32);return result;}
__forceinline Record_1400670E0* InlineRecord(unsigned char version,int id){D2_ASSERT(version>=1&&version<=3);if(id>=0){auto tables=g_0000000141D259C0[version].pDataTables;if((U64)id<tables->nRecords_1368)return &tables->pRecords_1368[id];}return nullptr;}
// Source family D2Common_11063, D2MOO Monsters.cpp1171; D2R versioned records and native no-null-check Levels contract retained.
// 0x00000001402514D0
int sub_00000001402514D0(unsigned char version,Room*room,int id){
auto level=sub_0000000140257E10(version,room?room->ex->level->id:0);
if(!(unsigned char)level->data[0x43])return id;
auto base=BaseId(version,id);auto record=sub_00000001400670E0(version,base);if(!record)return id;
for(int i=0;i<(unsigned char)level->data[0x43];++i){int candidate=Read<short>(level->data+0x46+i*2);if(BaseId(version,candidate)==base)return candidate;}
auto original=InlineRecord(version,id);int count=original?(unsigned char)original->aData[0x85]:0;
int result=id;int next=Read<short>(record->aData+0x34);
for(int i=0;i<count;++i){auto nextRecord=InlineRecord(version,next);if(!nextRecord||Read<short>(nextRecord->aData+0xfc)>Read<short>(level->data+0x26)+1)return result;result=next;next=Read<short>(nextRecord->aData+0x34);}return result;}
