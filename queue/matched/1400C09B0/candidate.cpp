#include "D2Assert.h"
struct Unit {char unknown[0x1bd];unsigned char tableIndex;};
Unit* sub_000000014006B290(int); // 0x000000014006B290
extern int g_PlayerIndex; // 0x0000000141DD2314
extern unsigned char g_0000000141C78ABF; // 0x0000000141C78ABF
struct D2DataTablesStrc;
struct D2DataTablesSlotStrc {D2DataTablesStrc* pDataTables;void* pReserved;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
struct Record_1400C09B0 {char data[0x78];};
struct Owner_1400C09B0 {char unknown[0x1610];Record_1400C09B0* records;};
// Non-original data-table count prefix view reads the observed11F0 field without redefining the shared table type.
inline int Count_1400C09B0(const D2DataTablesStrc* table){return *(const int*)((const char*)table+0x11B8);}
// Selects the active table version, validates an index and returns the owner's corresponding record.
// 0x00000001400C09B0
Record_1400C09B0* sub_00000001400C09B0(Owner_1400C09B0* p,int index){if(index<0)return nullptr;unsigned char version;if(sub_000000014006B290(g_PlayerIndex)){auto unit=sub_000000014006B290(g_PlayerIndex);version=unit?unit->tableIndex:3;}else version=g_0000000141C78ABF;if(!version){version=3;}else{D2_ASSERT(version>=1&&version<=3);}if(index>=Count_1400C09B0(g_aDataTables[version].pDataTables))return nullptr;return p->records+index;}
