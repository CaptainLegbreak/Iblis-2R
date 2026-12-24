#include <cstdint>

struct D2GameStrc
{
    char unk0x00[0x106];
    unsigned char nItemsTxtVersion;         // 0x106
    char unk0x107[0x170 - 0x107];
    int frame;                         // 0x170
};

struct Record_14045EAA0
{
    char unk0x00[0x1BC];
    int nValue;                             // 0x1BC
};

struct Source_14045EAA0
{
    char unk0x00[0x1C4];
    short nRecordId;                        // 0x1C4
};

struct Target_14045EAA0
{
    char unk0x00[0x44];
    int nValue;                             // 0x44
};

struct Args_14045EAA0
{
    Target_14045EAA0* pTarget;              // 0x00
    char unk0x08[0x28 - 0x08];
    Source_14045EAA0* pSource;              // 0x28
};

struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nId);   // 0x0000000140067390

// 0x000000014045EAA0
void sub_000000014045EAA0(D2GameStrc* pGame, void* pUnused, Args_14045EAA0* pArgs)
{
    Target_14045EAA0* pTarget = pArgs->pTarget;
    Source_14045EAA0* pSource = pArgs->pSource;
    if (pSource && pSource->nRecordId > 0)
    {
        Record_14045EAA0* pRecord = (Record_14045EAA0*)((void*)sub_0000000140067390(pGame->nItemsTxtVersion, pSource->nRecordId));
        pTarget->nValue = (!pRecord ? 0 : pRecord->nValue) + pGame->frame;
    }
}
