#include "D2Assert.h"
struct D2UnitStrc { int dwUnitType; int dwClassId; char unknown[4]; int nMode; char gap[0x1BD-0x10]; unsigned char tableIndex; };
// Linked monster flags: the byte at +4 supplies the high-bit eligibility flag.
struct Linked_14006CB50 { char unknown[4]; unsigned char nFlags4; char gap05; unsigned short nFlags6; char tail[0x128-8]; };
Linked_14006CB50* sub_000000014006CB50(unsigned char nVersion, int nIndex); // 0x000000014006CB50
struct Unit_14029D900;
int sub_000000014029D720(Unit_14029D900* pUnit, const unsigned int* pMask); // 0x000000014029D720
// iblis: differs callee body returns EAX1/0 for a bit-mask query; this caller tests EAX, not an address
struct D2DataTablesStrc { char unknown[0x410]; const unsigned int* pMask; };
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion) { D2_ASSERT(nVersion>=1 && nVersion<=3); return g_aDataTables[nVersion].pDataTables; }
inline unsigned GetRecordFlags(Linked_14006CB50* p,unsigned mask){if(!p)return 0;return p->nFlags4 & mask;}
// 0x0000000140294290
int sub_0000000140294290(D2UnitStrc* pUnit,int includeDead){
 if(!pUnit||pUnit->dwUnitType!=1)return 0;
 if(pUnit->nMode!=12&&(!includeDead||pUnit->nMode!=0))return 0;
 if(sub_000000014029D720(reinterpret_cast<Unit_14029D900*>(pUnit),DATATBLS_GetDataTables(pUnit->tableIndex)->pMask))return 0;
 auto record=sub_000000014006CB50(pUnit->tableIndex,pUnit->dwClassId);
 if(!record)return 0; unsigned int flags=GetRecordFlags(record,0x80); if(flags)return 1;return 0;
 return 1;
}
