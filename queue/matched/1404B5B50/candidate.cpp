// Orders a unit to walk to a point as 0x1404B59E0 does, and first records on its AI command 5 which way to go there: 8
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
struct Point_1404B59E0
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
struct Linked_14006CB50
{
    char unk0x00[0xF1];
    unsigned char nWalkFlags;               // 0xF1
};
bool sub_00000001404B59E0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, Point_1404B59E0* pPoint);   // 0x00000001404B59E0
AiCommand* sub_0000000140339B40(D2GameStrc*, D2UnitStrc*, int);   // 0x0000000140339B40
// Argument 1 is unused (LTCG drops its setup); what the callers passed there is not known.
Linked_14006CB50* sub_000000014006CB50(unsigned char nVersion, int nIndex);   // 0x000000014006CB50

inline int HasFlag_1404B5B50(D2GameStrc* pGame, int nClassId)
{
    Linked_14006CB50* pRecord = sub_000000014006CB50(pGame->nItemsTxtVersion, nClassId);
    if (!pRecord)
        return 0;
    return pRecord->nWalkFlags & 1;
}

// 0x00000001404B5B50
bool sub_00000001404B5B50(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pUnused, Point_1404B59E0* pPoint)
{
    bool bResult = false;
    if (pUnit && pPoint && pPoint->nX && pPoint->nY)
    {
        bResult = sub_00000001404B59E0(pGame, pUnit, pUnused, pPoint);
        AiCommand* pCommand = sub_0000000140339B40(nullptr, pUnit, 5);
        if (pCommand)
        {
            pCommand->x = !HasFlag_1404B5B50(pGame, pUnit->dwClassId) ? 1 : 8;
            pCommand->y = pPoint->nX;
            pCommand->nKind = pPoint->nY;
            pCommand->nNext = 4;
        }
        AiCommand* pNext = sub_0000000140339B40(nullptr, pUnit, 4);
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
