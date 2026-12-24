
## 2r-lanes0406-esk (esk), 2026-12-19 22:00:57

Full primaryComposit110..267 GetWeaponClassCode +exact2D7410/2D4C60 caller proof: ALLseven actualslots(Unit,type,class,mode,inventory,out,version). Complete actual Inventory1719 bodyloc +Items913 flag,1115normalcode,1132twohandcode,1172component,2929CanEquip helpers. Canonical273EC0 is WEAPONCLASS-ID-from-record(version,index), NOTCanEquip (earlier sourcelead loosely named it); correctopaqueAPI kept. Allactual5 retail assertions retained.

FOUR launches/THREE valid semantic bodies: firstsource extraction accidentally started at prototype's addresscomment and duplicatedheader functions, compileerror corrected immediately. Firstcompletevalid1546normalized hasLOCALhelpercalls, notnativefullinline baseline; forcingactualsourcehelpersinline removeslocalcalls andrestoresall5asserts,2211/native2339. Non-original composition of actual nullableUnitType accessor +sameItemDataByType source improves2259/native2339. No extraaccesses/validityassumptions introduced, no fakeclobbers/parity claims.

Remaining mainframe/componentRSI/RDI cycle, CanEquip seconddata reload vs cachedpointer/nullguard, playerclassfallback code layout and duplicatedmapper return arms. All13x8B class-table lookups retained g141641580 (no staticreread); source-known globalextent. Sourcefull fields Itemrecord unsignedC8/CC classcodes andcomponent124, CharStats signedbase48, MonStats2 flag6/base10 correspondactualsource types; actualUnit/ItemData/inventoryprefixes. No qualifiers, inventedpadding/formals/uses, arithmeticsteering or code/toolflag changes. ActualreturnCODE int hascommentexplaining legacyvoidcaller just discardedreturn.
#include "D2Assert.h"
struct ItemData{char gap0[0x18];unsigned flags;};
struct Unit{unsigned type,classId;int id;char gapC[4];ItemData*data;char gap18[0x1A5];unsigned char version;};
struct Inventory{unsigned signature;};struct Grid{char gap[0x18];Unit**items;};struct GridInfo;
extern GridInfo g_GridInfo; // 0x1418A6950
Grid*sub_000000014023E110(Inventory*,int,GridInfo*); // 0x14023E110
Unit*sub_000000014023FBB0(Inventory*); // 0x14023FBB0
void sub_0000000140241890(Inventory*,Unit*); // 0x140241890
int sub_0000000140241B30(Unit*,Inventory*,unsigned char); // 0x140241B30
int sub_000000014022CD00(void*,int); // 0x14022CD00
unsigned short sub_000000014022D2B0(unsigned char,unsigned); // 0x14022D2B0
struct Record_140214DE0{char gap0[0xC8];unsigned weaponCode,twoHandCode;char gapD0[0x54];unsigned char component;};
Record_140214DE0*sub_0000000140214DE0(unsigned char,unsigned); // 0x140214DE0
struct Record_14006E750{char gap0[0x48];int baseWeapon;};Record_14006E750*sub_000000014006E750(unsigned char,int); // 0x14006E750
struct Linked_140067150{char gap0[6];unsigned char flags;char gap7[9];unsigned baseWeapon;};Linked_140067150*sub_0000000140067150(unsigned char,int); // 0x140067150
struct ClassEntry{int code,id;};extern const ClassEntry g_classes[13]; // 0x141641580
__forceinline int COMPOSIT_GetWeaponClassIdFromCode(int code){for(int i=0;i<13;++i)if(g_classes[i].code==code)return g_classes[i].id;return 0;}
__forceinline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
__forceinline unsigned ClassId(Unit*u){if(!u)return ~0u;return u->classId;}
__forceinline Unit*INVENTORY_GetItemFromBodyLoc(Inventory*inv,int slot){if(!inv)return nullptr;if(inv->signature!=0x1020304)return nullptr;if((unsigned)slot>12)return nullptr;auto grid=sub_000000014023E110(inv,0,&g_GridInfo);if(!grid)return nullptr;return grid->items[slot];}
// Non-original composition of the actual nullable UnitType accessor with the same source ItemDataByType operation; no added accesses or validity assumptions.
__forceinline int Type(Unit*u){if(!u)return 6;return u->type;}
__forceinline ItemData*ItemDataByType(Unit*u){if(Type(u)!=4)return nullptr;return u->data;}
__forceinline unsigned ItemFlag(Unit*u,unsigned flag){auto data=ItemDataByType(u);if(data)return data->flags&flag;return 0;}
__forceinline int ITEMS_CanBeEquipped(Unit*u){if(u)return !ItemFlag(u,0x100)&&!ItemFlag(u,0x4000);return 0;}
__forceinline unsigned char ITEMS_GetComponent(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type==4);auto row=sub_0000000140214DE0(u->version,u->classId);D2_ASSERT(row);return row->component;}
__forceinline unsigned short ITEMS_GetWeaponClassId(Unit*u){return sub_000000014022D2B0(Version(u),ClassId(u));}
__forceinline unsigned ITEMS_GetWeaponClassCode(Unit*u){if(u&&u->type==4){auto row=sub_0000000140214DE0(u->version,u->classId);if(row)return row->weaponCode;}return 0;}
__forceinline unsigned ITEMS_Get2HandWeaponClassCode(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type==4);auto row=sub_0000000140214DE0(u->version,u->classId);D2_ASSERT(row);return row->twoHandCode;}
#define WEAPONCLASS_HTH 0x20687468
#define WEAPONCLASS_HT2 0x20327468
#define WEAPONCLASS_1SS 0x20737331
#define WEAPONCLASS_1JS 0x20736A31
#define WEAPONCLASS_1JT 0x20746A31
#define WEAPONCLASS_1ST 0x20747331
// Complete primaryComposit110..267 +exact2D7410/2D4C60 callers establish allseven moderninputs. Full source Inventory1719/Items913,1115,1132,1172,2929 helpers retained, versionedrecord APIsopaque. No fake inputs/clobbers, aliases or dependencybody recovery.
// 0x14028EE00
int sub_000000014028EE00(Unit* pUnit,unsigned nUnitType,unsigned nClass,int nMode,void* inventory,int* pWeaponClassId,unsigned char version)
// iblis: differs completeprimarytargetreturn is weaponclassCODE and ownnative returns it inEAX; older exactwrappervoidview simplydiscardedthat actualreturn. Allseven actualinputs unchanged.
{
    auto pInventory=static_cast<Inventory*>(inventory);
    unsigned char nComponent = 0;

    switch (nUnitType)
    {
    case 0:
    {
        Unit* pItem = 0;
        if (pInventory)
        {
            pItem = INVENTORY_GetItemFromBodyLoc(pInventory, 4);
            if (pItem && ITEMS_CanBeEquipped(pItem))
            {
                if (pItem->type != 4)
                {
                    return 0;
                }

                nComponent = ITEMS_GetComponent(pItem);
                if (nComponent == 5 || nComponent == 6)
                {
                    goto CheckClass;
                }
            }

            pItem = INVENTORY_GetItemFromBodyLoc(pInventory, 5);
            if (pItem)
            {
                if (!ITEMS_CanBeEquipped(pItem))
                {
                    pItem = 0;
                }
                else
                {
                    nComponent = ITEMS_GetComponent(pItem);
                }
            }
        }

CheckClass:
        Record_14006E750* pCharStatsTxtRecord = sub_000000014006E750(Version(pUnit),(int)nClass);
        if (nMode == 0 || nMode == 0x11 || !pItem || (nComponent != 5 && nComponent != 6))
        {
            *pWeaponClassId = COMPOSIT_GetWeaponClassIdFromCode(pCharStatsTxtRecord->baseWeapon);
            return pCharStatsTxtRecord->baseWeapon;
        }

        Unit* pRightHandItem = INVENTORY_GetItemFromBodyLoc(pInventory, 4);
        if (!ITEMS_CanBeEquipped(pRightHandItem))
        {
            pRightHandItem = 0;
        }

        Unit* pLeftHandItem = INVENTORY_GetItemFromBodyLoc(pInventory, 5);
        if (!ITEMS_CanBeEquipped(pLeftHandItem))
        {
            pLeftHandItem = 0;
        }

        if (nClass == 4)
        {
            if (sub_000000014022CD00(pRightHandItem, 0x2D) && sub_000000014022CD00(pLeftHandItem, 0x2D))
            {
                Unit* pPrimaryWeapon = sub_000000014023FBB0(pInventory);
                if (!pPrimaryWeapon)
                {
                    sub_0000000140241890(pInventory, pRightHandItem);
                    pPrimaryWeapon = pRightHandItem;
                }

                const int nWeaponClass1 = ITEMS_GetWeaponClassId(pPrimaryWeapon);
                int nWeaponClass2;
                if (pRightHandItem == pPrimaryWeapon)
                {
                    nWeaponClass2 = ITEMS_GetWeaponClassId(pLeftHandItem);
                }
                else
                {
                    nWeaponClass2 = ITEMS_GetWeaponClassId(pRightHandItem);
                }
                if (nWeaponClass1 == 2)
                {
                    if (nWeaponClass2 == 2)
                    {
                        *pWeaponClassId = COMPOSIT_GetWeaponClassIdFromCode(WEAPONCLASS_1SS);
                        return WEAPONCLASS_1SS;
                    }

                    if (nWeaponClass2 == 3)
                    {
                        *pWeaponClassId = COMPOSIT_GetWeaponClassIdFromCode(WEAPONCLASS_1JS);
                        return WEAPONCLASS_1JS;
                    }
                }
                else if (nWeaponClass1 == 3)
                {
                    if (nWeaponClass2 == 3)
                    {
                        *pWeaponClassId = COMPOSIT_GetWeaponClassIdFromCode(WEAPONCLASS_1JT);
                        return WEAPONCLASS_1JT;
                    }

                    if (nWeaponClass2 == 2)
                    {
                        *pWeaponClassId = COMPOSIT_GetWeaponClassIdFromCode(WEAPONCLASS_1ST);
                        return WEAPONCLASS_1ST;
                    }
                }

                *pWeaponClassId = COMPOSIT_GetWeaponClassIdFromCode(WEAPONCLASS_1SS);
                return WEAPONCLASS_1SS;
            }
        }
        else if (nClass == 6)
        {
            if (sub_000000014022CD00(pRightHandItem, 0x2D) && sub_000000014022CD00(pLeftHandItem, 0x2D))
            {
                *pWeaponClassId = COMPOSIT_GetWeaponClassIdFromCode(WEAPONCLASS_HT2);
                return WEAPONCLASS_HT2;
            }
        }

        int nWeaponClassCode;
        if (sub_0000000140241B30(pUnit,pInventory,0) == 2)
        {
            nWeaponClassCode = ITEMS_Get2HandWeaponClassCode(pItem);
        }
        else
        {
            nWeaponClassCode = ITEMS_GetWeaponClassCode(pItem);
        }
        *pWeaponClassId = COMPOSIT_GetWeaponClassIdFromCode(nWeaponClassCode);
        return nWeaponClassCode;
    }
    case 1:
    {
        Linked_140067150* pMonStats2TxtRecord = sub_0000000140067150(version,(int)nClass);
        if (!pMonStats2TxtRecord)
        {
            *pWeaponClassId = COMPOSIT_GetWeaponClassIdFromCode(WEAPONCLASS_HTH);
            return WEAPONCLASS_HTH;
        }

        if ((nMode == 0 || nMode == 0xC) && !(pMonStats2TxtRecord->flags & 1))
        {
            *pWeaponClassId = COMPOSIT_GetWeaponClassIdFromCode(WEAPONCLASS_HTH);
            return WEAPONCLASS_HTH;
        }

        *pWeaponClassId = COMPOSIT_GetWeaponClassIdFromCode(pMonStats2TxtRecord->baseWeapon);
        return pMonStats2TxtRecord->baseWeapon;
    }
    case 2:
        *pWeaponClassId = COMPOSIT_GetWeaponClassIdFromCode(WEAPONCLASS_HTH);
        return WEAPONCLASS_HTH;
    }

    *pWeaponClassId = 0;
    return 0;
}
