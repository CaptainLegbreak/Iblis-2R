// Supported full source: Codex D2Common/ITEMS/ItemMods.cpp1742 ITEMMODS_AddPropertyToItemStatList.
// Current eleven-slot ABI corroborated by exact Prop17/2D22D0 callers; slot2 is retained but semantic identity unknown.
// The Codex reconstruction's explicitly non-original empty debug loop is omitted; no deadcode is introduced.
#include "D2Assert.h"
struct Unit;struct Property;struct StatList;struct StatRecord;
// Non-original read-only prefix view of the real stat-cost record, nValShift at14.
struct Record_1400F94C0 {char prefix[0x14];unsigned char nValShift;};
Record_1400F94C0* GetStatRecord(unsigned char,int); // 0x00000001400F94C0
StatList* ITEMMODS_GetOrCreateStatList(Unit*,Unit*,int,int); // 0x00000001402CD720
int STATLIST_SetStatValue(unsigned char,StatList*,int,int,unsigned short); // 0x0000000140254220
void STATLIST_AddStat(unsigned char,StatList*,int,int,unsigned short); // 0x0000000140254130
int GetBaseStat(StatList*,int,StatRecord*); // 0x0000000140250EA0
inline int STATLIST_GetStatValue(unsigned char version,StatList* list,int stat,unsigned short layer){auto record=GetStatRecord(version,stat);if(!record)return 0;return GetBaseStat(list,(stat<<16)+layer,reinterpret_cast<StatRecord*>(record));}
inline int ITEMMODS_AddPropertyToItemStatList(unsigned char version,void* reserved,Unit* unit,Unit* item,const Property* property,int set,unsigned short stat,unsigned short layer,int value,int state,int flags){
 if(!property)return 0;if(!value)return 0;
 D2_ASSERT(version!=0);
 auto record=GetStatRecord(version,static_cast<short>(stat));if(!record)return 0;
 auto list=ITEMMODS_GetOrCreateStatList(unit,item,state,flags);if(!list)return 0;
 if(set){
  unsigned char shift=record->nValShift;
  STATLIST_SetStatValue(version,list,static_cast<short>(stat),value<<shift,layer);
  if(stat==58&&!STATLIST_GetStatValue(version,list,326,0))STATLIST_SetStatValue(version,list,326,1,0);
 }else{
  STATLIST_AddStat(version,list,static_cast<short>(stat),value<<record->nValShift,layer);
  if(stat==58)STATLIST_AddStat(version,list,326,1,0);
 }
 return value;
}

struct Unit{int type;int classId;};struct Property{int id,layer,min,max;};
struct Record_14025BCE0{char pad[0x10F];unsigned char nMinDam,nMaxDam,nMinMisDam,nMaxMisDam,n2HandMinDam,n2HandMaxDam;char tail[0x1C0-0x115];};
Record_14025BCE0* sub_000000014025BCE0(unsigned char,unsigned); // 0x000000014025BCE0
int sub_00000001402D1030(void*,int,int); // 0x00000001402D1030
int ITEMSIsA(void*,int); // 0x0000000140273980
int sub_000000014026FA00(Unit*); // 0x000000014026FA00
int BaseCode(Unit*); // 0x000000014026E470
void SetUnitStat(Unit*,int,int,int); // 0x0000000140254410
int Prop06(unsigned char,int,Unit*,Unit*,const Property*,int,unsigned short,unsigned short,int,int,int,Unit*); // 0x00000001402D1990
struct Table_1407D2F30;
int FindCode(const Table_1407D2F30*,unsigned); // 0x00000001407D2F30
struct Tables{char pad[0x258];Table_1407D2F30* codes;char tail[0x15C0-0x260];Record_14025BCE0* items;};
struct D2DataTablesSlotStrc{Tables* pDataTables;void* unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
// iblis: differs actual dataset slot and typed item/code table prefix, primary Codex ItemTbls.cpp669 lookup uses direct indexed item record after successful code lookup.
inline Record_14025BCE0* LookupCode(unsigned char version,unsigned code,int* id){D2_ASSERT(version>=1&&version<=3);auto tables=g_aDataTables[version].pDataTables;int index=FindCode(tables->codes,code);if(index<0){*id=0;return nullptr;}*id=index;return &tables->items[index];}
inline Record_14025BCE0* ItemRecord(unsigned char v,Unit* unit,Unit* item){if(unit&&unit->type==4)return sub_000000014025BCE0(v,unit->classId);return sub_000000014025BCE0(v,item?item->classId:-1);}
inline int ApplyRatio_293A70(int value,int multiplier,int divisor){if(!divisor)return 0;if(value>0x100000){if(divisor>(value>>4))return (int)((long long)multiplier*value/divisor);return (int)((unsigned int)multiplier*(unsigned int)(value/divisor));}if(multiplier>0x10000){if(divisor>(multiplier>>4))return (int)((long long)multiplier*value/divisor);return (int)((unsigned int)value*(unsigned int)(multiplier/divisor));}return (int)((unsigned int)multiplier*(unsigned int)value)/divisor;}
// Primary Codex ItemMods.cpp2032/65F010 PropertyFunc07; exact ordinary property dispatch index7. Source-known item/basecode/stat helpers and real ApplyRatio body.
// 0x00000001402D1CC0
int sub_00000001402D1CC0(unsigned char version,int nType,Unit* pUnit,Unit* pItem,const Property* pProperty,int nSet,unsigned short nStatId,int nLayer,int nValue,int nState,int fStatList,Unit* pTargetUnit)
{
    if (!pProperty)
    {
        return 0;
    }

    if (!nValue)
    {
        nValue = sub_00000001402D1030(pItem, pProperty->min, pProperty->max);
    }

    const int nItemUnitType = pItem ? pItem->type : 6;
    if (nItemUnitType != 4)
    {
        ITEMMODS_AddPropertyToItemStatList(version,nullptr,pUnit,pItem,pProperty, nSet, 18, 0, nValue, nState,fStatList);
        ITEMMODS_AddPropertyToItemStatList(version,nullptr,pUnit,pItem,pProperty, nSet, 17, 0, nValue, nState,fStatList);
        return 1;
    }

    int nClassId;
    if (pUnit && pUnit->type == 4)
    {
        nClassId = pUnit->classId;
    }
    else
    {
        nClassId = pItem->classId;
    }

    Record_14025BCE0* pItemsTxtRecord = sub_000000014025BCE0(version,nClassId);
    if (!pItemsTxtRecord)
    {
        return 0;
    }

    int nItemId;
    Record_14025BCE0* pBaseRecord = LookupCode(version,BaseCode(pItem), &nItemId);
    if (pBaseRecord && ITEMSIsA(pItem, 45))
    {
        if (pBaseRecord->nMinDam)
        {
            SetUnitStat(pItem, 21, pBaseRecord->nMinDam, 0);
        }

        if (pBaseRecord->n2HandMinDam)
        {
            SetUnitStat(pItem, 23, pBaseRecord->n2HandMinDam, 0);
        }

        if (sub_000000014026FA00(pItem) && pBaseRecord->nMinMisDam)
        {
            SetUnitStat(pItem, 159, pBaseRecord->nMinMisDam, 0);
        }
    }

    pBaseRecord = LookupCode(version,BaseCode(pItem), &nItemId);
    if (pBaseRecord && ITEMSIsA(pItem, 45))
    {
        if (pBaseRecord->nMaxDam)
        {
            SetUnitStat(pItem, 22, pBaseRecord->nMaxDam, 0);
        }

        if (pBaseRecord->n2HandMaxDam)
        {
            SetUnitStat(pItem, 24, pBaseRecord->n2HandMaxDam, 0);
        }

        if (sub_000000014026FA00(pItem) && pBaseRecord->nMaxMisDam)
        {
            SetUnitStat(pItem, 160, pBaseRecord->nMaxMisDam, 0);
        }
    }

    LookupCode(version,BaseCode(pItem), &nItemId);
    LookupCode(version,BaseCode(pItem), &nItemId);
    LookupCode(version,BaseCode(pItem), &nItemId);
    LookupCode(version,BaseCode(pItem), &nItemId);

    unsigned char nMax = pItemsTxtRecord->n2HandMaxDam;
    if (nMax <= pItemsTxtRecord->nMaxDam)
    {
        nMax = pItemsTxtRecord->nMaxDam;
    }

    const int nMaxDamage = nMax;
    if (ITEMSIsA(pItem, 45) && nMaxDamage + ApplyRatio_293A70(nMaxDamage, nValue, 100) <= nMaxDamage)
    {
        return Prop06(version,nType, pUnit, pItem, pProperty, nSet, nStatId, 0, 1, nState, fStatList, pTargetUnit);
    }

    ITEMMODS_AddPropertyToItemStatList(version,nullptr,pUnit,pItem,pProperty, nSet, 18, 0, nValue, nState,fStatList);
    ITEMMODS_AddPropertyToItemStatList(version,nullptr,pUnit,pItem,pProperty, nSet, 17, 0, nValue, nState,fStatList);
    return nValue;
}

