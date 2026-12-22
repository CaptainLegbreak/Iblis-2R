#include "D2Assert.h"
typedef unsigned char uint8_t;
struct Record_1401B7560
{
    char unk0x00[0x4E];
    short nCode;                    // 0x4E
};
Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId); // 0x000000014006CD90

struct Skill_1401CBB50 { short nId; };
struct Info_1401CBB50
{
    Skill_1401CBB50* pSkill;        // 0x00
    char unk0x08[0x0C];
    unsigned char nFlags;           // 0x14
};
struct Data_1401CBB50
{
    char unk0x00[0x18];
    Info_1401CBB50* pInfo;          // 0x18
};
struct Unit_1401CBB50
{
    int nType;                      // 0x00
    char unk0x04[8];
    int nMode;                      // 0x0C
    char unk0x10[0xF0];
    Data_1401CBB50* pData;          // 0x100
    char unk0x108[0xB5];
    uint8_t nVersion;               // 0x1BD
};
void sub_00000001401D23B0(Unit_1401CBB50* pUnit, int nArg, int bFlag); // 0x1401D23B0
void sub_00000001401D4B30(Unit_1401CBB50* pUnit, int nArg, int bFlag); // 0x1401D4B30

inline int IsCasting_1401CBB50(Unit_1401CBB50* pUnit)
{
    switch (pUnit->nType) {
    case 0:
        return pUnit->nMode == 0x12;
    case 1:
        return pUnit->nMode == 0x0E;
    }
    return 0;
}

// 0x1401CBB50
void sub_00000001401CBB50(Unit_1401CBB50* pUnit, int nArg)
{
    D2_ASSERT(pUnit);
    Data_1401CBB50* pData = pUnit->pData;
    if (!pData)
        return;
    Info_1401CBB50* pInfo = pData->pInfo;
    if (!pInfo || !IsCasting_1401CBB50(pUnit))
        return;
    Record_1401B7560* pRecord = sub_000000014006CD90(pUnit->nVersion, pInfo->pSkill->nId);
    if (!pRecord)
        return;
    switch (pRecord->nCode) {
    case 0x43:
        if (pInfo->nFlags & 1)
            sub_00000001401D4B30(pUnit, nArg, 1);
        break;
    case 0x4C:
        sub_00000001401D23B0(pUnit, nArg, 1);
        break;
    }
}
