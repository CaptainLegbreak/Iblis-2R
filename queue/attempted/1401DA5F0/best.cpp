#include "D2Assert.h"
typedef unsigned char uint8_t;
typedef unsigned int uint32_t;
struct Unit_1401DA5F0
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char pad008[0x1BD - 0x08];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct Record_140214DE0
{
    char pad000[0x12E];
    short wType;                            // 0x12E
};
struct ItemTypeRecord
{
    char pad000[0x0A];
    unsigned char nBodyLoc1;                // 0x0A
    unsigned char nBodyLoc2;                // 0x0B
};
void* sub_0000000140133DC0();   // 0x0000000140133DC0
int IsA(void*,int);   // 0x000000014022CD00
Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex);   // 0x0000000140214DE0
ItemTypeRecord* sub_0000000140226B90(unsigned char, int);   // 0x0000000140226B90
struct Slot_1401DA5F0
{
    char pad000[0x5D8];
    int nBodyLoc;                           // 0x5D8
};
inline ItemTypeRecord* GetItemType_1401DA5F0(Unit_1401DA5F0* pItem)
{
    if (pItem->dwUnitType != 4)
        return nullptr;
    Record_140214DE0* pRecord = sub_0000000140214DE0(pItem->nItemsTxtVersion, pItem->dwClassId);
    D2_ASSERT(pRecord);
    return sub_0000000140226B90(pItem->nItemsTxtVersion, pRecord->wType);
}

struct Locs { unsigned char a, b; };
inline Locs GetLocs(Unit_1401DA5F0* pItem) { ItemTypeRecord* p = GetItemType_1401DA5F0(pItem); if (p) return { p->nBodyLoc1, p->nBodyLoc2 }; return { 0, 0 }; }
inline void GetLocs2(Unit_1401DA5F0* pItem, unsigned char& a, unsigned char& b) { ItemTypeRecord* p = GetItemType_1401DA5F0(pItem); if (p) { a = p->nBodyLoc1; b = p->nBodyLoc2; } else { a = 0; b = 0; } }
inline bool Fits(int n, unsigned char a, unsigned char b) { return n && (a == n || b == n); }
inline Unit_1401DA5F0* GetCursor() { return static_cast<Unit_1401DA5F0*>(sub_0000000140133DC0()); }
inline bool IsType(Unit_1401DA5F0* p, int n) { return IsA(p, n) != 0; }
// Whether the item on the cursor may go in this slot; type 0x35 goes anywhere.
// 0x00000001401DA5F0
bool sub_00000001401DA5F0(Slot_1401DA5F0* pSlot)
{
    void* pUnit = sub_0000000140133DC0(); Unit_1401DA5F0* pItem = static_cast<Unit_1401DA5F0*>(pUnit);
    bool bAny = IsA(pUnit, 0x35) != 0;
    if (!pItem || bAny)
        return true;
    ItemTypeRecord* p = GetItemType_1401DA5F0(pItem);
    unsigned char a = p ? p->nBodyLoc1 : 0; unsigned char b = p ? p->nBodyLoc2 : 0;
    return Fits(pSlot->nBodyLoc, a, b);
}
