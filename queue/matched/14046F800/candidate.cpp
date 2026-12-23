#include <cstdint>

struct Object_1402019A0;

struct Record_14046F800
{
    char pad000[0x198];
    int nValue;                 // 0x198
};

struct Game_14046F800
{
    char pad000[0x106];
    unsigned char nType;        // 0x106
};

struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId);   // 0x000000014006CD90
int sub_00000001402C1610(unsigned char nVersion, Object_1402019A0* pUnit, int nValue, int nId, int nArg);   // 0x00000001402C1610
void sub_00000001403B6710(Object_1402019A0* pUnit, int nValue, int nId);   // 0x00000001403B6710
void RefreshEvents(Game_14046F800* pGame, Object_1402019A0* pUnit, int nArg1, int nArg2);   // 0x0000000140379610

// Looks the record up, applies its value to the unit, then refreshes the unit; 0 when the record is missing.
// 0x000000014046F800
int sub_000000014046F800(Game_14046F800* pGame, Object_1402019A0* pUnit, int nId, int nArg)
{
    Record_14046F800* pRecord = (Record_14046F800*)((void*)sub_000000014006CD90(pGame->nType, nId));
    if (!pRecord)
        return 0;
    int nValue = sub_00000001402C1610(pGame->nType, pUnit, pRecord->nValue, nId, nArg);
    sub_00000001403B6710(pUnit, nValue, nId);
    RefreshEvents(pGame, pUnit, 0, 0);
    return 1;
}
