struct Unit_14045B570_Data;
struct Game
{
    char aUnknown000[0x170];
    int frame;                              // 0x170
};
struct Order_14045B570
{
    char aUnknown00[0x48];
    int nValue;                             // 0x48
    int nKind;                              // 0x4C
};
struct Unit
{
    int type;                               // 0x000
    int classId;                            // 0x004
    char aUnknown008[0x010 - 0x008];
    Order_14045B570* pMonsterData;          // 0x010
    char aUnknown018[0x1BD - 0x018];
    unsigned char tableIndex;               // 0x1BD
};
struct Record_14006CAE0
{
    char aUnknown00[0x3E];
    unsigned char nFlags;                   // 0x3E
};
Record_14006CAE0* sub_000000014006CAE0(unsigned char nVersion, int nId);   // 0x000000014006CAE0
int sub_000000014045A390(Game* game, Unit* owner, Unit* target);   // 0x000000014045A390
void Event(Game*, Unit*, int, unsigned int, void*, int, int, int);   // 0x0000000140336310

struct Call_14045B570
{
    Game* pGame;                            // 0x00
    Unit* pOwner;                           // 0x08
    char aUnknown10[0x18 - 0x10];
    bool bSecond;                           // 0x18
    int nValue;                             // 0x1C
    int nDelay;                             // 0x20
};

inline int HasFlag_14045B570(Unit* pUnit)
{
    if (!pUnit || pUnit->type != 1)
        return 0;
    Record_14006CAE0* pRecord = sub_000000014006CAE0(pUnit->tableIndex, pUnit->classId);
    if (!pRecord)
        return 0;
    return pRecord->nFlags & 1;
}
inline void SetOrder_14045B570(Unit* pUnit, int nKind, int nValue)
{
    if (!HasFlag_14045B570(pUnit))
        return;
    if (pUnit->type != 1)
        return;
    Order_14045B570* pOrder = pUnit->pMonsterData;
    if (!pOrder)
        return;
    pOrder->nKind = nKind;
    pOrder->nValue = nValue;
}

// For each monster in range of the call: gives it the call's order (kind 1 or 2) and wakes it after the delay.
// 0x000000014045B570
int sub_000000014045B570(Unit* pUnit, Call_14045B570* pCall)
{
    if (!sub_000000014045A390(pCall->pGame, pCall->pOwner, pUnit))
        return 0;
    int nOrder = pCall->nValue;
    int& nValue = nOrder;
    if (!pCall->bSecond)
        SetOrder_14045B570(pUnit, 1, nValue);
    else
        SetOrder_14045B570(pUnit, 2, nValue);
    Event(pCall->pGame, pUnit, 10, pCall->pGame->frame + pCall->nDelay, nullptr, 0, 0, 0);
    return 1;
}
