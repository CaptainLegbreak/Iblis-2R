#include "D2Assert.h"
struct Inventory{unsigned signature;};struct Unit;struct Grid{char gap[0x18];Unit**slots;};struct GridInfo;
struct Record_14025BCE0{char data[0x1C0];};struct SkillRecord{char gap[0x208];unsigned char weaponSelect;};struct Skill{SkillRecord*row;char gap8[0xC];unsigned flags;};struct SkillList{char gap[0x18];Skill*used;};struct ItemData{char gap[0x18];unsigned flags;};
struct Unit{int type,classId;char gap8[8];ItemData*data;char gap18[0xE8];SkillList*skills;char gap108[0xB5];unsigned char version;};
void* GetInventory(Unit*); // 0x000000014027D6D0
// iblis: differs complete submitted27D6D0 actual inventory pointergetter, equivalentordinaryunitprefix.
int INVENTORY_GetEquippedWeapon(Inventory*,Unit**,int*,int*); // 0x00000001402884A0
bool DualWield(Unit*); // 0x00000001402844D0
// iblis: differs complete matched2844D0 exactbool result, equivalentunitprefix.
Grid* INVENTORY_GetGrid(Inventory*,int,GridInfo*); // 0x0000000140285100
// iblis: differs the same object under the type this unit uses
extern GridInfo g_GridInfo; // 0x0000000141995918
// iblis: differs canonical GridInfoStrc/GridInfo denote same actual ordinarybody-grid descriptor.
Unit* LeftWeapon(Inventory*); // 0x0000000140286B70
unsigned short WeaponClass(unsigned char,unsigned); // 0x0000000140273EC0
Record_14025BCE0* sub_000000014025BCE0(unsigned char,unsigned); // 0x000000014025BCE0
Unit* INVENTORY_GetCompositItem(Inventory*,unsigned char); // 0x0000000140286D50
int IsA(void*,int); // 0x0000000140273980
struct HandContext{Unit*unit;Inventory*inventory;HandContext(Unit*u,Inventory*i):unit(u),inventory(i){}Unit* GetMainHand()const;};
bool UseOtherHand(const HandContext*); // 0x0000000140282980
int HasWeaponCapability(Unit*); // 0x0000000140284320
// iblis: differs the same object under the type this unit uses
// Known ordinary predicate from complete matched2844D0 precondition and true weaponselector role; unchanged opaque fullsingleformal.
inline unsigned char Component(Unit*u){D2_ASSERT(u->type==4);auto r=sub_000000014025BCE0(u->version,u->classId);D2_ASSERT(r);return(unsigned char)r->data[0x124];}
// non-original: reading the comparison back through a reference only settles which registers the search loop takes; a local, an
// inline helper and a bool were tried first.
__forceinline int HoldFlag(bool bFlag)
{
    int nValue = bFlag;
    int& nHeld = nValue;
    return nHeld;
}

inline Unit* MainHand(Inventory* pInventory)
{
    if (pInventory->signature != 0x1020304)
        return nullptr;
    Grid* pGrid = INVENTORY_GetGrid(pInventory, 0, &g_GridInfo);
    if (!pGrid)
        return nullptr;
    Unit* pWeapon = LeftWeapon(pInventory);
    for (int i = 0; i < 11; ++i)
    {
        Unit* pItem = pGrid->slots[i];
        if (!pItem)
            continue;
        const int nItemType = WeaponClass(pItem->version, pItem->classId);
        if (nItemType == 2 || nItemType == 3 || nItemType == 12)
        {
            if (HoldFlag(pItem == pWeapon))
                return pItem;
        }
        else if (Component(pItem) == 5)
        {
            return pItem;
        }
    }
    return nullptr;
}
inline Unit* HandContext::GetMainHand()const{return MainHand(inventory);}
inline int ItemFlag(Unit* u, unsigned int mask)
{
    if (u->type == 4 && u->data)
        return u->data->flags & mask;
    return 0;
}

inline bool CanEquip(Unit*u){if(!u)return false;return !ItemFlag(u,0x100)&&!ItemFlag(u,0x4000);}

// The weapon the unit uses for its current skill.
// 0x00000001402826C0
Unit* PLAYER_GetWeaponForSkill(Unit* pUnit)
{
    if (!pUnit)
        return nullptr;
    Inventory* pInventory = (Inventory*)GetInventory(pUnit);
    if (!pInventory)
        return nullptr;

    Unit* pEquipped;
    int nBodyLoc;
    int bLeft;
    INVENTORY_GetEquippedWeapon(pInventory, &pEquipped, &nBodyLoc, &bLeft);
    if (DualWield(pUnit))
    {
        HandContext tContext = { pUnit, pInventory };

        Unit* pMain = MainHand(pInventory);
        Unit* pOff = INVENTORY_GetCompositItem(pInventory, 6);
        const bool bMainWeapon = IsA(pMain, 45) != 0;
        const bool bOffWeapon = IsA(pOff, 45) != 0;

        Skill* pSkill = pUnit->skills ? pUnit->skills->used : nullptr;
        bool bUseOff;
        if (pSkill)
        {
            if (!pSkill->row)
                return pEquipped;
            switch (pSkill->row->weaponSelect)
            {
            case 1:
                bUseOff = true;
                break;
            case 2:
                if (!bMainWeapon)
                {
                    if (!bOffWeapon)
                        return nullptr;
                    bUseOff = true;
                }
                else
                {
                    bUseOff = bOffWeapon && (pSkill->flags & 0x2000);
                }
                break;
            case 3:
                bUseOff = UseOtherHand(&tContext);
                break;
            case 4:
                return nullptr;
            default:
                bUseOff = !pMain || !bMainWeapon;
                break;
            }
        }
        else
        {
            if (pUnit->type != 1)
                return pEquipped;
            bUseOff = UseOtherHand(&tContext);
        }

        if (bUseOff)
        {
            if (bOffWeapon && CanEquip(pOff))
                return pOff;
        }
        else
        {
            if (bMainWeapon && CanEquip(pMain))
                return pMain;
        }

        if (pUnit->type == 1 && HasWeaponCapability(pUnit))
            return nullptr;
    }
    return pEquipped;
}
