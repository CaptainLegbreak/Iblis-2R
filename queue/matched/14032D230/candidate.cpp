struct Entry_14032D230
{
    char pad0x00[0x24];
    unsigned char nFlags;                   // 0x24
};

struct Link_14032D230
{
    Entry_14032D230* pEntry;                // 0x00
};

struct Data_14032D230
{
    char pad0x00[0x18];
    Link_14032D230* pLink;                  // 0x18
};

struct Unit
{
    int type;                         // 0x00
    char pad0x004[0x08];
    int mode;                               // 0x0C
    char pad0x010[0xF0];
    Data_14032D230* pPath;                  // 0x100
};

struct Game
{
    char pad0x000[0x170];
    int nValue;                             // 0x170
};

void sub_000000014034D920(Game* pGame, Unit* pUnit);   // 0x000000014034D920
void STATLIST_SetUnitStat(Unit* p,int stat,int value,unsigned short layer);   // 0x000000014020E5D0
void UNITS_ChangeAnimMode(Unit*, int); // 0x140238380

// 0x000000014032D230
void sub_000000014032D230(Game* pGame, Unit* pUnit, int nMode)
{
    sub_000000014034D920(pGame, pUnit);

    if (pUnit && pUnit->type == 0)
    {
        bool bApply = false;
        switch (pUnit->mode)
        {
        case 4:
        case 9:
        case 19:
            bApply = true;
            break;
        case 13:
            if (pUnit->pPath && pUnit->pPath->pLink && pUnit->pPath->pLink->pEntry && (pUnit->pPath->pLink->pEntry->nFlags & 0x10))
                bApply = true;
            break;
        }
        if (bApply)
            STATLIST_SetUnitStat(pUnit, 0xB7, pGame->nValue, 0);
    }

    UNITS_ChangeAnimMode(pUnit, nMode);
}
