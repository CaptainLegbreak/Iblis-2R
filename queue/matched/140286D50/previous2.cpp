// 0x0000000140286D50  Source/D2Common/Inventory/Inventory.cpp
// Based on Iblis-Codex INVENTORY_GetCompositItem (Source/D2Common/INVENTORY/Inventory.cpp): the body-location item
// that supplies a graphics component (a one-handed weapon fills the left or right hand by whether it is the main
// weapon). D2R asserts the inventory signature.
#include "D2Assert.h"

struct D2UnitStrc {unsigned type,index;char gap[0x1BD-8];unsigned char version;};
struct Record_14025BCE0 {char data[0x1C0];};
Record_14025BCE0* sub_000000014025BCE0(unsigned char,unsigned); // 0x000000014025BCE0
unsigned short sub_0000000140273EC0(unsigned char,unsigned); // 0x0000000140273EC0
struct GridInfo;

struct Inventory
{
    int signature;                                 // +0x00
};

struct Grid
{
    char _unk0x00[0x18];
    D2UnitStrc** slots;                            // +0x18
};

extern GridInfo g_GridInfo; // 0x0000000141995918
// iblis: differs the tree names this record GridInfoStrc for the global and GridInfo in INVENTORY_GetGrid; one type here

struct Info;
Grid* INVENTORY_GetGrid(Inventory* inventory,size_t index,const Info* info);   // 0x0000000140285100
D2UnitStrc* sub_0000000140286B70(Inventory* pInventory);   // 0x0000000140286B70
// Actual Items.cpp accessors, inlined retail field accesses and unchanged retail assertion macros.
inline unsigned short ITEMS_GetTypeFromCode(D2UnitStrc* p){return sub_0000000140273EC0(p->version,p->index);}
inline unsigned char ITEMS_GetComponent(D2UnitStrc* p){D2_ASSERT(p->type==4);auto* r=sub_000000014025BCE0(p->version,p->index);D2_ASSERT(r);return (unsigned char)r->data[0x124];}

// 0x0000000140286D50
D2UnitStrc* INVENTORY_GetCompositItem(Inventory* pInventory, unsigned char nComponent)
{
    if (!pInventory)
    {
        return nullptr;
    }

    if (pInventory->signature != 0x1020304)
    {
        return nullptr;
    }

    Grid* pInventoryGrid = INVENTORY_GetGrid(pInventory, 0, (const Info*)&g_GridInfo);
    if (!pInventoryGrid)
    {
        return nullptr;
    }

    D2UnitStrc* pLeftHandItem = sub_0000000140286B70(pInventory);
    for (int i = 0; i < 11; ++i)
    {
        D2UnitStrc* pItem = pInventoryGrid->slots[i];
        if (pItem)
        {
            const int nWeaponClass = ITEMS_GetTypeFromCode(pItem);
            if (nWeaponClass == 2 || nWeaponClass == 3 || nWeaponClass == 12)
            {
                if (nComponent == 6)
                {
                    if (pItem != pLeftHandItem)
                    {
                        return pItem;
                    }
                }
                else if (nComponent == 5 && pItem == pLeftHandItem)
                {
                    return pItem;
                }
            }
            else
            {
                if (ITEMS_GetComponent(pItem) == nComponent)
                {
                    return pItem;
                }
            }
        }
    }

    return nullptr;
}

