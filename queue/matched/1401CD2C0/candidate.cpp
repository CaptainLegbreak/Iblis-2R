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

StatList* sub_0000000140254A60(D2UnitStrc* pUnit);                                      // 0x0000000140254A60
StatRecord* sub_00000001400F94C0(unsigned char nDataFlag, int nStatId);                 // 0x00000001400F94C0
int sub_0000000140250EA0(StatList* pStatList, int nStatKey, StatRecord* pStatRecord);   // 0x0000000140250EA0
struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId);   // 0x000000014006CD90
void sub_000000014010F530(int nSoundId, void* pUnit, void* a3, void* a4, bool a5);      // 0x000000014010F530

// 0x00000001401CD2C0
void sub_00000001401CD2C0(D2UnitStrc* pUnit)
{
    StatList* pStatList = sub_0000000140254A60(pUnit);
    if (!pStatList)
    {
        return;
    }

    unsigned char nDataFlag = !pUnit ? 0 : pUnit->tableIndex;
    StatRecord* pStatRecord = sub_00000001400F94C0(nDataFlag, 0x15E);
    int nVal = pStatRecord ? sub_0000000140250EA0(pStatList, 0x15E0000, pStatRecord) : 0;
    D2Record164* pRecord = reinterpret_cast<D2Record164*>(((void*)sub_000000014006CD90(nDataFlag, nVal)));
    if (!pRecord)
    {
        return;
    }

    short nSoundId = pRecord->nSoundId;
    if (nSoundId > 0)
    {
        sub_000000014010F530(nSoundId, pUnit, nullptr, nullptr, false);
    }
}
