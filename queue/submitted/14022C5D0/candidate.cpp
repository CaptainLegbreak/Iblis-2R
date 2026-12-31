// iblis: std:c++17
struct Unit;
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct IntVector_14022C270
{
    int* pData;                             // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    int* begin() const { return pData; }
    int* end() const { return pData + nSize; }
    __forceinline ~IntVector_14022C270()
    {
        if (!bNotOwned)
        {
            int* const pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    __forceinline IntVector_14022C270(int* p, unsigned long long n)
    {
        nSize = 0; pData = p; nCapacity = n; bNotOwned = 1; }
};
// A list with room for six numbers of its own.
struct IntVector6 : IntVector_14022C270
{
    int aStorage[6];

    __forceinline IntVector6() : IntVector_14022C270((int*)aStorage, 6) {}
};

int sub_000000014022C270(Unit* pItem, IntVector_14022C270* pTypes);   // 0x000000014022C270
void* sub_0000000140236970(Unit* pUnit);   // 0x0000000140236970
bool sub_000000014022C110(Unit* u, int type);   // 0x000000014022C110

struct Inventory
{
    unsigned int signature;               // 0x00
};
struct Grid
{
    char unk0x00[0x18];
    Unit** slots;                           // 0x18
};
struct Info;
struct GridInfo;
extern GridInfo g_GridInfo;   // 0x00000001418A6950
Grid* INVENTORY_GetGrid(Inventory* pInventory, unsigned long long nIndex, const Info* pInfo);   // 0x000000014023E110

inline Unit* INVENTORY_GetItemFromBodyLoc(Inventory* pInventory, unsigned long long nBodyLoc)
{
    if (pInventory->signature != 0x1020304 || nBodyLoc > 12)
        return nullptr;
    Grid* const pGrid = INVENTORY_GetGrid(pInventory, 0, reinterpret_cast<const Info*>(&g_GridInfo));
    return pGrid ? pGrid->slots[nBodyLoc] : nullptr;
}
inline int* Find(int* p, int* pEnd, const int& n)
{
    for (; p != pEnd; ++p)
        if (*p == n)
            break;
    return p;
}
inline bool Contains(const IntVector_14022C270& t, const int& n) { return Find(t.begin(), t.end(), n) != t.end(); }

// Whether an item worn by a unit holds inside it one of the types that another item holds and the worn item at
// the given place doesn't. The item itself doesn't count.
// 0x000000014022C5D0
bool sub_000000014022C5D0(Unit* pUnit, Unit* pItem, int nBodyLoc)
{
    if (!pUnit)
        return false;
    IntVector6 tTypes;
    if (sub_000000014022C270(pItem, &tTypes))
    {
        if (Inventory* const pInventory = static_cast<Inventory*>(sub_0000000140236970(pUnit)))
        {
            const long long nPlace = nBodyLoc;
            for (long long i = 1; i < 13; ++i)
            {
                Unit* const pWorn = INVENTORY_GetItemFromBodyLoc(pInventory, i);
                if (!pWorn || pWorn == pItem)
                    continue;
                IntVector6 tHeld;
                if (i == nPlace)
                    sub_000000014022C270(pWorn, &tHeld);
                for (const int nType : tTypes)
                {
                    if (!Contains(tHeld, nType) && sub_000000014022C110(pWorn, nType))
                        return true;
                }
            }
        }
    }
    return false;
}
