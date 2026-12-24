#include <cstdint>

struct D2UnitStrc;
struct D2ActiveRoomStrc;
struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
};
struct ItemRecord_140366020
{
    char unk0x00[0x2E6];
    short nHandlerIndex;                    // 0x2E6
};

D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nId);   // 0x0000000140067390

typedef int (*Handler_140366020)(D2GameStrc* pGame, D2UnitStrc* pUnit, int nItemId, int nParam);
extern Handler_140366020 const g_0000000141572898[];   // 0x0000000141572898

// 0x0000000140366020
int sub_0000000140366020(D2GameStrc* pGame, D2UnitStrc* pUnit, int nItemId, int nParam)
{
    if (!pGame || !pUnit || !UNITS_GetRoom(pUnit))
        return 0;
    ItemRecord_140366020* pRecord = (ItemRecord_140366020*)((void*)sub_0000000140067390(pGame->nItemsTxtVersion, nItemId));
    if (!pRecord)
        return 0;
    short nIndex = pRecord->nHandlerIndex;
    if ((unsigned short)nIndex > 1)
        return 0;
    Handler_140366020 pHandler = g_0000000141572898[nIndex];
    if (!pHandler)
        return 1;
    return pHandler(pGame, pUnit, nItemId, nParam);
}
