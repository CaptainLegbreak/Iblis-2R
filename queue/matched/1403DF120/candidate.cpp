struct Game
{
    char pad000[0x170];
    int nFrame;                             // 0x170
};
struct Unit
{
    int nType;                              // 0x000
    char pad004[0x0C - 0x04];
    int mode;                              // 0x00C
    char pad010[0x124 - 0x10];
    unsigned int flags;                    // 0x124
    unsigned int secondaryFlags;                  // 0x128
};
void sub_000000014035F140(Game* pGame, Unit* pUnit, unsigned char bForce);   // 0x000000014035F140
void EVENT_SetEvent(Game*, Unit*, int, unsigned int, int, int, int);   // 0x00000001402EC310
inline bool IsDead_1403DF120(const Unit* pUnit)
{
    if (!pUnit)
        return true;
    if (pUnit->flags & 0x10000)
        return true;
    switch (pUnit->nType)
    {
    case 0:
        if (pUnit->mode == 0 || pUnit->mode == 0x11)
            return true;
        return false;
    case 1:
        if (pUnit->mode == 0 || pUnit->mode == 0xC)
            return true;
        return false;
    }
    if (pUnit->secondaryFlags & 0x4000000)
        return true;
    return false;
}

// Refreshes a living unit and does so again in 75 frames.
// 0x00000001403DF120
void sub_00000001403DF120(Game* pGame, Unit* pUnit, int nValue)
{
    if (IsDead_1403DF120(pUnit))
        return;
    sub_000000014035F140(pGame, pUnit, 0);
    EVENT_SetEvent(pGame, pUnit, 7, pGame->nFrame + 75, nValue, 0, 0);
}
