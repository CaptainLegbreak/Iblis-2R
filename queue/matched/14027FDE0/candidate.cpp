#include <cstdint>

struct Record_14027FDE0
{
    char aPad[0x32];
    unsigned char nKind;    // 0x32
};

struct Path_14027FDE0
{
    char aPad[0x18];
    short** ppIds;          // 0x18
};

struct Unit_14027FDE0
{
    char aPad000[0x100];
    Path_14027FDE0* pPath;  // 0x100
    char aPad108[0xB5];
    unsigned char nVersion; // 0x1BD
};

struct Record_1401B7560;
Record_1401B7560* sub_000000014006CD90(uint8_t nVersion, int nId);   // 0x000000014006CD90

// 0x000000014027FDE0
int sub_000000014027FDE0(Unit_14027FDE0* pUnit, int nMode, int nValue)
{
    switch (nMode)
    {
    case 0:
        if (nValue == 10)
            return 1;
        if (nValue == 18 && pUnit && pUnit->pPath && pUnit->pPath->ppIds)
        {
            Record_14027FDE0* pRecord = (Record_14027FDE0*)((void*)sub_000000014006CD90(pUnit->nVersion, **pUnit->pPath->ppIds));
            if (pRecord && pRecord->nKind == 10)
                return 1;
        }
        break;
    case 1:
        if (nValue == 7)
            return 1;
        break;
    }
    return 0;
}
