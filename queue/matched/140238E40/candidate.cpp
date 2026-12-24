#include <cstdint>

struct Record_140238E40
{
    char aPad[0x32];
    unsigned char nKind;    // 0x32
};

struct Path_140238E40
{
    char aPad[0x18];
    short** ppIds;          // 0x18
};

struct Unit_140238E40
{
    char aPad000[0x100];
    Path_140238E40* pPath;  // 0x100
    char aPad108[0xB5];
    unsigned char nVersion; // 0x1BD
};

struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(uint8_t nVersion, int nId);   // 0x0000000140067390

// 0x0000000140238E40
int sub_0000000140238E40(Unit_140238E40* pUnit, int nMode, int nValue)
{
    switch (nMode)
    {
    case 0:
        if (nValue == 10)
            return 1;
        if (nValue == 18 && pUnit && pUnit->pPath && pUnit->pPath->ppIds)
        {
            Record_140238E40* pRecord = (Record_140238E40*)((void*)sub_0000000140067390(pUnit->nVersion, **pUnit->pPath->ppIds));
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
