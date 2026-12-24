#include <cstdint>

struct Object_1401B5340;

struct Record_140424070
{
    char pad000[0x198];
    int nValue;                 // 0x198
};

struct Game_140424070
{
    char pad000[0x106];
    unsigned char nType;        // 0x106
};

struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nId);   // 0x0000000140067390
int sub_000000014028D240(unsigned char nVersion, Object_1401B5340* pUnit, int nValue, int nId, int nArg);   // 0x000000014028D240
void sub_000000014036A9E0(Object_1401B5340* pUnit, int nValue, int nId);   // 0x000000014036A9E0
void RefreshEvents(Game_140424070* pGame, Object_1401B5340* pUnit, int nArg1, int nArg2);   // 0x000000014032DF20

// Looks the record up, applies its value to the unit, then refreshes the unit; 0 when the record is missing.
// 0x0000000140424070
int sub_0000000140424070(Game_140424070* pGame, Object_1401B5340* pUnit, int nId, int nArg)
{
    Record_140424070* pRecord = (Record_140424070*)((void*)sub_0000000140067390(pGame->nType, nId));
    if (!pRecord)
        return 0;
    int nValue = sub_000000014028D240(pGame->nType, pUnit, pRecord->nValue, nId, nArg);
    sub_000000014036A9E0(pUnit, nValue, nId);
    RefreshEvents(pGame, pUnit, 0, 0);
    return 1;
}
