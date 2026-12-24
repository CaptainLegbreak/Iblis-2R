#include "D2Assert.h"

typedef unsigned char uint8_t;

struct Record_1400670E0
{
    char unk0x00[0x3C];
    uint8_t nFlags3C;                       // 0x3C
    char unk0x3D;
    uint8_t nFlags3E;                       // 0x3E
    char unk0x3F[0x50 - 0x3F];
    short nGroup;                           // 0x50
    char unk0x52[0x1FC - 0x52];
};

struct Linked_140067150
{
    char unk0x00[0xF0];
    uint8_t nFlags;                         // 0xF0
    char unk0xF1[0x128 - 0xF1];
};

struct BitMatrix_1403D6A20
{
    unsigned long long nSize;               // 0x00
    char unk0x08[0x08];
    unsigned int* pBits;                    // 0x10
    char unk0x18[0x10];
    int nStride;                            // 0x28
};

struct D2DataTablesStrc
{
    char unk0x0000[0x1430];
    BitMatrix_1403D6A20 tExclusions;        // 0x1430
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

struct Unit_1403D6A20
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    char unk0x08[0x1BD - 0x08];
    uint8_t nVersion;                       // 0x1BD
};

struct Requirement_1403D6A20
{
    char unk0x00[0x04];
    unsigned short nLevel;                  // 0x04
    uint8_t bEnabled;                       // 0x06
    char unk0x07[0x02];
    uint8_t nCheck;                         // 0x09
    short aGroups[2];                       // 0x0A
};

extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
extern int g_dwBitMasks[];   // 0x0000000141578EC0

Record_1400670E0* sub_00000001400670E0(uint8_t nVersion, int nId);   // 0x00000001400670E0
Linked_140067150* sub_0000000140067150(uint8_t nVersion, int nIndex);   // 0x0000000140067150

inline D2DataTablesStrc* DATATBLS_GetDataTables(uint8_t nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline int BITMATRIX_Test(const BitMatrix_1403D6A20* pMatrix, int nX, int nY)
{
    if (nX < 0 || (unsigned long long)nX >= pMatrix->nSize || nY < 0 || (unsigned long long)nY >= pMatrix->nSize)
        return 0;
    return (pMatrix->pBits + nY * pMatrix->nStride)[nX >> 5] & g_dwBitMasks[nX & 31];
}

inline int UNITS_GetClassId_1403D6A20(const Unit_1403D6A20* pUnit)
{
    int nClassId = -1;
    if (pUnit)
        nClassId = pUnit->dwClassId;
    return nClassId;
}

inline unsigned int LINKED_GetFlags_1403D6A20(const Linked_140067150* pLinked, unsigned int nMask)
{
    if (!pLinked)
        return 0;
    return pLinked->nFlags & nMask;
}

inline unsigned int RECORD_GetFlags3C_1403D6A20(const Record_1400670E0* pRecord, unsigned int nMask)
{
    if (!pRecord)
        return 0;
    return pRecord->nFlags3C & nMask;
}

inline unsigned int RECORD_GetFlags3E_1403D6A20(const Record_1400670E0* pRecord, unsigned int nMask)
{
    if (!pRecord)
        return 0;
    return pRecord->nFlags3E & nMask;
}

// Checks whether a requirement holds for a unit: it must be enabled (and under level 100 unless bIgnoreLevel), the
// unit's group must not be excluded by either listed group, and the record check named by nCheck must pass.
// 0x00000001403D6A20
int sub_00000001403D6A20(Unit_1403D6A20* pUnit, const Requirement_1403D6A20* pRequirement, int bIgnoreLevel)
{
    if (!pRequirement->bEnabled)
        return 0;
    if (!bIgnoreLevel && pRequirement->nLevel >= 100)
        return 0;

    uint8_t nVersion = !pUnit ? 0 : pUnit->nVersion;
    for (int i = 0; i < 2; ++i)
    {
        short nGroup = pRequirement->aGroups[i];
        if (nGroup <= 0)
            break;

        D2DataTablesStrc* pDataTables = DATATBLS_GetDataTables(nVersion);
        if (pUnit && pUnit->dwUnitType == 1)
        {
            Record_1400670E0* pRecord = sub_00000001400670E0(nVersion, pUnit->dwClassId);
            if (pRecord && BITMATRIX_Test(&pDataTables->tExclusions, pRecord->nGroup, nGroup))
                return 0;
        }
    }

    switch (pRequirement->nCheck)
    {
    case 1:
    {
        Linked_140067150* pLinked = sub_0000000140067150(nVersion, UNITS_GetClassId_1403D6A20(pUnit));
        if (!pLinked)
            return 0;
        if (!LINKED_GetFlags_1403D6A20(pLinked, 0x10))
            return 0;
        return 1;
    }
    case 2:
    {
        Record_1400670E0* pRecord = sub_00000001400670E0(nVersion, UNITS_GetClassId_1403D6A20(pUnit));
        if (RECORD_GetFlags3C_1403D6A20(pRecord, 2))
            return 0;
        pRecord = sub_00000001400670E0(nVersion, UNITS_GetClassId_1403D6A20(pUnit));
        if (RECORD_GetFlags3E_1403D6A20(pRecord, 2))
            return 0;
        return 1;
    }
    case 3:
    {
        Linked_140067150* pLinked = sub_0000000140067150(nVersion, UNITS_GetClassId_1403D6A20(pUnit));
        if (!pLinked)
            return 0;
        unsigned int nFlags = LINKED_GetFlags_1403D6A20(pLinked, 4);
        if (nFlags)
            return 1;
        return 0;
    }
    }
    return 1;
}
