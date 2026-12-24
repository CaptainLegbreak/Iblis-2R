#include <cstdint>

struct StatList;
struct StatRecord;

struct D2UnitStrc
{
    char pad0[0x1BD];
    unsigned char tableIndex;
};

struct D2Record164
{
    char pad0[0x164];
    short nSoundId;
};

StatList* sub_000000014020EC20(D2UnitStrc* pUnit);                                      // 0x000000014020EC20
StatRecord* sub_00000001400DD5D0(unsigned char nDataFlag, int nStatId);                 // 0x00000001400DD5D0
int sub_000000014020BB00(StatList* pStatList, int nStatKey, StatRecord* pStatRecord);   // 0x000000014020BB00
struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nId);   // 0x0000000140067390
void sub_00000001400F0180(int nSoundId, void* pUnit, void* a3, void* a4, bool a5);      // 0x00000001400F0180

// 0x000000014018ADE0
void sub_000000014018ADE0(D2UnitStrc* pUnit)
{
    StatList* pStatList = sub_000000014020EC20(pUnit);
    if (!pStatList)
    {
        return;
    }

    unsigned char nDataFlag = !pUnit ? 0 : pUnit->tableIndex;
    StatRecord* pStatRecord = sub_00000001400DD5D0(nDataFlag, 0x15E);
    int nVal = pStatRecord ? sub_000000014020BB00(pStatList, 0x15E0000, pStatRecord) : 0;
    D2Record164* pRecord = reinterpret_cast<D2Record164*>(((void*)sub_0000000140067390(nDataFlag, nVal)));
    if (!pRecord)
    {
        return;
    }

    short nSoundId = pRecord->nSoundId;
    if (nSoundId > 0)
    {
        sub_00000001400F0180(nSoundId, pUnit, nullptr, nullptr, false);
    }
}
