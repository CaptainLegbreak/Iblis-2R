// Orders a unit to walk to a point as 0x140469DD0 does, and first records on its AI command 5 which way to go there: 9
// when the monster's record has that flag. Returns whether the walk started.

struct D2GameStrc
{
    char unk0x000[0x106];
    unsigned char nItemsTxtVersion;             // 0x106
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
};
struct Point_140469DD0
{
    int n00;                                // 0x00
    int nX;                                 // 0x04
    int nY;                                 // 0x08
};
struct AiCommand
{
    unsigned char reserved[20];
    int x, y;                               // 0x14
    int nKind;                              // 0x1C
    int nNext;                              // 0x20
};
struct Linked_140067150
{
    char unk0x00[0xF1];
    unsigned char nWalkFlags;               // 0xF1
};
bool sub_0000000140469DD0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, Point_140469DD0* pPoint);   // 0x0000000140469DD0
AiCommand* sub_00000001402EF0E0(D2GameStrc*, D2UnitStrc*, int);   // 0x00000001402EF0E0
// Argument 1 is unused (LTCG drops its setup); what the callers passed there is not known.
Linked_140067150* sub_0000000140067150(unsigned char nVersion, int nIndex);   // 0x0000000140067150

inline int HasFlag_14046A060(D2GameStrc* pGame, int nClassId)
{
    Linked_140067150* pRecord = sub_0000000140067150(pGame->nItemsTxtVersion, nClassId);
    if (!pRecord)
        return 0;
    return pRecord->nWalkFlags & 2;
}

// 0x000000014046A060
bool sub_000000014046A060(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, Point_140469DD0* pPoint)
{
    bool bResult = false;
    if (pUnit && pPoint && pPoint->nX && pPoint->nY)
    {
        bResult = sub_0000000140469DD0(pGame, pUnit, pUnused, pPoint);
        AiCommand* pCommand = sub_00000001402EF0E0(nullptr, pUnit, 5);
        if (pCommand)
        {
            pCommand->x = !HasFlag_14046A060(pGame, pUnit->dwClassId) ? 1 : 9;
            pCommand->y = pPoint->nX;
            pCommand->nKind = pPoint->nY;
            pCommand->nNext = 4;
        }
        AiCommand* pNext = sub_00000001402EF0E0(nullptr, pUnit, 4);
        if (pNext)
        {
            pNext->x = pPoint->nX;
            pNext->y = pPoint->nY;
            pNext->nKind = 12;
            pNext->nNext = 10;
        }
    }
    return bResult;
}
