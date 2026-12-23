// True when either of two body locations has a label text and, given a unit, when the unit's inventory holds an item
// in one of them.
struct IAllocator_1402227E0 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_1402227E0* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: storage not owned
    char aBuffer[16];                       // 0x18

    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};
String_140035890 sub_000000014021AC20(int nBodyLoc, int nUnused2, int nUnused3, int nFlags);   // 0x000000014021AC20

struct Inventory
{
    unsigned int signature;                 // 0x00
};
struct Unit;
struct Grid
{
    char pad[0x18];
    Unit** slots;                           // 0x18
};
struct Info;
struct GridInfo;
extern GridInfo g_GridInfo;   // 0x0000000141995918
struct Unit_14027D6D0;
Inventory* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
Grid* INVENTORY_GetGrid(Inventory* inventory, size_t index, const Info* info);   // 0x0000000140285100

inline Unit* INVENTORY_GetItemFromBodyLoc(Inventory* pInventory, unsigned char nBodyLoc)
{
    if (pInventory->signature == 0x1020304 && nBodyLoc < 13)
    {
        Grid* pGrid = INVENTORY_GetGrid(pInventory, 0, reinterpret_cast<const Info*>(&g_GridInfo));
        if (pGrid)
            return pGrid->slots[nBodyLoc];
    }
    return nullptr;
}

// 0x00000001402227E0
bool sub_00000001402227E0(void* pUnused, Unit_14027D6D0* pUnit, unsigned char nBodyLoc1, unsigned char nBodyLoc2)
{
    const bool bHasText = sub_000000014021AC20(nBodyLoc1, 0, 0, 0).nSize > 0 || sub_000000014021AC20(nBodyLoc2, 0, 0, 0).nSize > 0;
    if (!bHasText || !pUnit)
        return bHasText;

    Inventory* pInventory = sub_000000014027D6D0(pUnit);
    if (!pInventory)
        return false;

    Unit* pItem1 = INVENTORY_GetItemFromBodyLoc(pInventory, nBodyLoc1);
    Unit* pItem2 = INVENTORY_GetItemFromBodyLoc(pInventory, nBodyLoc2);
    return pItem1 || pItem2;
}
