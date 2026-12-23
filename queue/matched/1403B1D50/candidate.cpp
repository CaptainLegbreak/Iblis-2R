#include <cstdint>

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct ItemRecord_1403B1D50
{
    char unk0x00[0x2E6];
    short nHandlerIndex;                    // 0x2E6
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId);   // 0x000000014006CD90

typedef int (*Handler_1403B1D50)(D2GameStrc* pGame, D2UnitStrc* pUnit, int nItemId, int nParam);
extern Handler_1403B1D50 const g_000000014164C6F8[];   // 0x000000014164C6F8

// 0x00000001403B1D50
int sub_00000001403B1D50(D2GameStrc* pGame, D2UnitStrc* pUnit, int nItemId, int nParam)
{
    if (!pGame || !pUnit || !UNITS_GetRoom(pUnit))
        return 0;
    ItemRecord_1403B1D50* pRecord = (ItemRecord_1403B1D50*)((void*)sub_000000014006CD90(pGame->nItemsTxtVersion, nItemId));
    if (!pRecord)
        return 0;
    short nIndex = pRecord->nHandlerIndex;
    if ((unsigned short)nIndex > 1)
        return 0;
    Handler_1403B1D50 pHandler = g_000000014164C6F8[nIndex];
    if (!pHandler)
        return 1;
    return pHandler(pGame, pUnit, nItemId, nParam);
}
