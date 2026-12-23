struct Entry_140378920
{
    char pad0x00[0x24];
    unsigned char nFlags;                   // 0x24
};

struct Link_140378920
{
    Entry_140378920* pEntry;                // 0x00
};

struct Data_140378920
{
    char pad0x00[0x18];
    Link_140378920* pLink;                  // 0x18
};

struct Unit
{
    int type;                         // 0x00
    char pad0x004[0x08];
    int mode;                               // 0x0C
    char pad0x010[0xF0];
    Data_140378920* pPath;                  // 0x100
};

struct Game_140378920
{
    char pad0x000[0x170];
    int nValue;                             // 0x170
};

void sub_0000000140398E40(Game_140378920* pGame, Unit* pUnit);   // 0x0000000140398E40
void sub_0000000140254410(Unit* p,int stat,int value,unsigned short layer);   // 0x0000000140254410
void UNITS_ChangeAnimMode(Unit*, int); // 0x14027F320

// 0x0000000140378920
void sub_0000000140378920(Game_140378920* pGame, Unit* pUnit, int nMode)
{
    sub_0000000140398E40(pGame, pUnit);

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
            sub_0000000140254410(pUnit, 0xB7, pGame->nValue, 0);
    }

    UNITS_ChangeAnimMode(pUnit, nMode);
}
