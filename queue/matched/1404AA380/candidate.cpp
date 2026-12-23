#include <cstdint>

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x170 - 0x107];
    int frame;                         // 0x170
};

struct Record_1404AA380
{
    char unk0x00[0x1BC];
    int nValue;                             // 0x1BC
};

struct Source_1404AA380
{
    char unk0x00[0x1C4];
    short nRecordId;                        // 0x1C4
};

struct Target_1404AA380
{
    char unk0x00[0x44];
    int nValue;                             // 0x44
};

struct Args_1404AA380
{
    Target_1404AA380* pTarget;              // 0x00
    char unk0x08[0x28 - 0x08];
    Source_1404AA380* pSource;              // 0x28
};

struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId);   // 0x000000014006CD90

// 0x00000001404AA380
void sub_00000001404AA380(D2GameStrc* pGame, void* pUnused, Args_1404AA380* pArgs)
{
    Target_1404AA380* pTarget = pArgs->pTarget;
    Source_1404AA380* pSource = pArgs->pSource;
    if (pSource && pSource->nRecordId > 0)
    {
        Record_1404AA380* pRecord = (Record_1404AA380*)((void*)sub_000000014006CD90(pGame->nItemsTxtVersion, pSource->nRecordId));
        pTarget->nValue = (!pRecord ? 0 : pRecord->nValue) + pGame->frame;
    }
}
