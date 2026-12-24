struct Unit_140236970;
void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970
struct Unit;
struct Inventory;
Unit*ITEMS_FindQuestItemInInventory(Inventory*pInventory,unsigned code,unsigned char diff);   // 0x00000001402E4180

struct Unit_14033EF40
{
    char unk0x00[0x8];
    int dwUnitId;                           // 0x08
};

// A fixed list of unit ids, unordered: a removal moves the last id into the gap.
template <int N>
struct IdList_14033EF40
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

struct Owner_14033EF40
{
    char unk0x00[0x20];
    IdList_14033EF40<32> tFirst;            // 0x020, count at 0x0A0
    char unk0xA4[0xF8 - 0xA4];
    int nKeys;                              // 0x0F8
    char unk0xFC[0x1E8 - 0xFC];
    IdList_14033EF40<32> tSecond;           // 0x1E8, count at 0x268
};

struct Context_14033EF40
{
    char unk0x000[0x104];
    unsigned char nSlot;                    // 0x104
};

struct Event_14033EF40
{
    Context_14033EF40* pContext;            // 0x00
    char unk0x08[0x10];
    Unit_14033EF40* pUnit;                  // 0x18
};

inline int GetUnitId_14033EF40(Unit_14033EF40* pUnit)
{
    int nId = !pUnit ? -1 : pUnit->dwUnitId;
    return nId;
}

// Drops the event's unit from both id lists, and one key from the count when the unit's inventory still holds a key
// ('ice ') in the context's slot.
// 0x000000014033EF40
void sub_000000014033EF40(Owner_14033EF40* pOwner, Event_14033EF40* pEvent)
{
    pOwner->tSecond.Remove(GetUnitId_14033EF40(pEvent->pUnit));
    pOwner->tFirst.Remove(GetUnitId_14033EF40(pEvent->pUnit));
    unsigned char nSlot = pEvent->pContext->nSlot;
    void* pInventory = sub_0000000140236970((Unit_140236970*)pEvent->pUnit);
    if (((void*)ITEMS_FindQuestItemInInventory((Inventory*)pInventory, 0x20656369, nSlot)))
        --pOwner->nKeys;
}
