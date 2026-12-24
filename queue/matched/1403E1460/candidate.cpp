#include "D2Assert.h"
struct StatList{char pad[0x1c];int ownership;char pad2[0xb2c];// non-original: variable trailing state-word view; extent is supplied by the native table count, not a claimed one-element array.
unsigned* states(){return reinterpret_cast<unsigned*>(reinterpret_cast<char*>(this)+0xB0C);}};
struct D2UnitStrc{int type;char pad[8];int mode;char pad2[0x78];StatList* stats;char pad3[0x98];unsigned flags;char pad4[0x91];unsigned char version;};
struct D2DataTablesStrc{char pad[0x298];int count;};struct D2DataTablesSlotStrc{D2DataTablesStrc* tables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x141D259C0
struct Record_140180910{char pad[0x12];unsigned char flags;};
Record_140180910* sub_0000000140180910(unsigned char,int); // 0x140180910
void sub_0000000140262540(D2UnitStrc*); // 0x140262540
__forceinline D2DataTablesStrc* Tables(unsigned char version){D2_ASSERT(version>=1&&version<=3);return g_aDataTables[version].tables;}
struct Unit_1403E13D0;
void sub_00000001403E13D0(Unit_1403E13D0* pUnit, int nValue);   // 0x00000001403E13D0
// Sets state 228 on the unit.
__forceinline void SetState228(D2UnitStrc* unit){D2_ASSERT(unit&&unit->version>=1&&unit->version<=3);{unsigned char version=unit->version;if(g_aDataTables[version].tables->count<=228)return;auto stats=unit->stats;if(stats&&stats->ownership<0){unsigned previous=stats->states()[0];stats->states()[0]=previous|0x10;if(!(previous&0x10)){unsigned char currentVersion=unit->version;int count=Tables(currentVersion)->count;stats->states()[(count+31)/32]|=0x10;auto record=sub_0000000140180910(currentVersion,228);if(record&&(record->flags&2))unit->flags|=8;}}sub_0000000140262540(unit);}
}

// Sets state 228 on the unit, then passes the value on.
// 0x1403E1460
void sub_00000001403E1460(D2UnitStrc* unit,int value)
{
    SetState228(unit);
    sub_00000001403E13D0((Unit_1403E13D0*)unit, value);
}
