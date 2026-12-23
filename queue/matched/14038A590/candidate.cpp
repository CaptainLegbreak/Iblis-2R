struct Unit_14027D6D0;
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
struct Unit;
struct Inventory;
Unit*ITEMS_FindQuestItemInInventory(Inventory*pInventory,unsigned code,unsigned char diff);   // 0x000000014032D450

struct Unit_14038A590
{
    char unk0x00[0x8];
    int dwUnitId;                           // 0x08
};

// A fixed list of unit ids, unordered: a removal moves the last id into the gap.
template <int N>
struct IdList_14038A590
{
    int aIds[N];
    unsigned short nCount;

    void Remove(int nId)
    {
        for (int i = 0; i < nCount; ++i)
        {
            if (aIds[i] == nId)
            {
                if (i != nCount - 1)
                    aIds[i] = aIds[nCount - 1];
                --nCount;
                return;
            }
        }
    }
};

struct Owner_14038A590
{
    char unk0x00[0x20];
    IdList_14038A590<32> tFirst;            // 0x020, count at 0x0A0
    char unk0xA4[0xF8 - 0xA4];
    int nKeys;                              // 0x0F8
    char unk0xFC[0x1E8 - 0xFC];
    IdList_14038A590<32> tSecond;           // 0x1E8, count at 0x268
};

struct Context_14038A590
{
    char unk0x000[0x104];
    unsigned char nSlot;                    // 0x104
};

struct Event_14038A590
{
    Context_14038A590* pContext;            // 0x00
    char unk0x08[0x10];
    Unit_14038A590* pUnit;                  // 0x18
};

inline int GetUnitId_14038A590(Unit_14038A590* pUnit)
{
    int nId = !pUnit ? -1 : pUnit->dwUnitId;
    return nId;
}

// Drops the event's unit from both id lists, and one key from the count when the unit's inventory still holds a key
// ('ice ') in the context's slot.
// 0x000000014038A590
void sub_000000014038A590(Owner_14038A590* pOwner, Event_14038A590* pEvent)
{
    pOwner->tSecond.Remove(GetUnitId_14038A590(pEvent->pUnit));
    pOwner->tFirst.Remove(GetUnitId_14038A590(pEvent->pUnit));
    unsigned char nSlot = pEvent->pContext->nSlot;
    void* pInventory = sub_000000014027D6D0((Unit_14027D6D0*)pEvent->pUnit);
    if (((void*)ITEMS_FindQuestItemInInventory((Inventory*)pInventory, 0x20656369, nSlot)))
        --pOwner->nKeys;
}
