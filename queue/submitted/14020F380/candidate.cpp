struct StatOwner_14020F380;
struct List;
typedef bool (*ExpireFn_14020F380)(StatOwner_14020F380* pOwner, int id, List* pList);
struct List
{
    StatOwner_14020F380* pOwner;                   // 0x00
    char pad08[0x14];
    int flags;                             // 0x1C
    int id;                             // 0x20
    float fExpires;                         // 0x24
    char pad28[0x40];
    List* next;                            // 0x68
    char pad70[0x18];
    ExpireFn_14020F380 pfnExpire;                  // 0x88
    List* pFirst;                           // 0x90
};
struct Unit
{
    char pad000[0x88];
    List* stats;                            // 0x088
    char pad090[0x12D];
    unsigned char tableIndex;               // 0x1BD
};
void STATLIST_FreeStatList(unsigned char nVersion, List* pList);   // 0x000000014020D610

// Ends the stat lists whose time is over: by the game's frame, or by the time that passed when there is no frame.
// 0x000000014020F380
void sub_000000014020F380(Unit* pUnit, int nFrame, float fPassed)
{
    if (!pUnit)
        return;
    List* pStats = pUnit->stats;
    if (!pStats || pStats->flags >= 0)
        return;
    const unsigned char nVersion = pUnit->tableIndex;
    List* pList = pStats->pFirst;
    if (nFrame)
    {
        while (pList)
        {
            const int flags = pList->flags;
            List* next = pList->next;
            bool bOver;
            if ((flags & 0x8000) && static_cast<float>(nFrame) >= pList->fExpires && pList->pOwner && pList->pfnExpire)
                bOver = pList->pfnExpire(pList->pOwner, pList->id, pList);
            else
                bOver = (flags & 2) && static_cast<float>(nFrame) >= pList->fExpires;
            if (bOver)
            {
                if (pList->flags >= 0)
                    STATLIST_FreeStatList(nVersion, pList);
                next = pStats->pFirst;
            }
            pList = next;
        }
    }
    else
    {
        while (pList)
        {
            const int flags = pList->flags;
            List* next = pList->next;
            bool bOver = false;
            if (flags & 0x8000)
            {
                pList->fExpires -= fPassed;
                if (pList->fExpires <= 0.0f)
                {
                    const ExpireFn_14020F380 pfnExpire = pList->pfnExpire;
                    bOver = pfnExpire(pList->pOwner, pList->id, pList);
                }
            }
            else if (flags & 2)
            {
                pList->fExpires -= fPassed;
                bOver = pList->fExpires <= 0.0f;
            }
            if (bOver)
            {
                if (pList->flags >= 0)
                    STATLIST_FreeStatList(nVersion, pList);
                next = pStats->pFirst;
            }
            pList = next;
        }
    }
}
