struct Item14033C690
{
    char _unk0x00[0x8];
    int nId;
};
struct Tracker14033C690
{
    char _unk0x00[0xB0];
    int nIds[3][5];
    char _unk0xEC[0x1C];
    bool bComplete[3];
    char _unk0x10B[0x9];
    int nCounts[3];
};
struct Owner14033C690
{
    char _unk0x00[0x20];
    Tracker14033C690 Tracker;
};

// Counts the item toward the first set that lists its id; five hits complete the set.
// 0x000000014033C690
void sub_000000014033C690(Owner14033C690* pOwner, Item14033C690* pItem)
{
    Tracker14033C690* pTracker = &pOwner->Tracker;
    int nId = !pItem ? -1 : pItem->nId;
    for (int nSet = 0; nSet < 3; ++nSet)
    {
        for (int i = 0; i < 5; ++i)
        {
            if (nId == pTracker->nIds[nSet][i])
            {
                ++pTracker->nCounts[nSet];
                if (pTracker->nCounts[nSet] >= 5)
                {
                    pTracker->bComplete[nSet] = true;
                }
                return;
            }
        }
    }
}
