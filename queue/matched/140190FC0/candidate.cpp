// Creates an item unit from a unique, a set or a 0xE8-byte row (by kind) for the client and returns it with the deleter
// that frees it. Returns an empty holder when the row's item code has no item class.
#include "D2Assert.h"

struct Unit;
struct Deleter_140191270
{
    unsigned long long aStorage[5];

    Deleter_140191270() : aStorage() { aStorage[0] = 1; }
    Deleter_140191270(Deleter_140191270&& tOther);
    ~Deleter_140191270();
};
struct UnitHolder_140191270
{
    Deleter_140191270 tDeleter;   // 0x00
    Unit* pUnit;                  // 0x28

    UnitHolder_140191270() : pUnit(nullptr) {}
};

struct Record_14008A210
{
    char aUnk00[0x28];
    unsigned int dwItemCode;      // 0x28
    char aUnk2C[0xC];
    short nLevel;                 // 0x38
    char aUnk3A[0x122];
};
struct Record_14008A1A0
{
    char aUnk00[0x28];
    unsigned int dwItemCode;      // 0x28
    char aUnk2C[8];
    short nLevel;                 // 0x34
    char aUnk36[0x196];
};
struct Record_140214DE0
{
    char aUnk00[0x10D];
    unsigned char nLevel;         // 0x10D
    char aUnk10E[0xB2];
};
struct Record_1401914B0
{
    char aUnk00[0x46];
    unsigned short wId;           // 0x46
    char aUnk48[0xA0];
};
static_assert(sizeof(Record_1401914B0) == 0xE8, "size");

struct Records_1401914B0
{
    Record_1401914B0* pData;              // 0x00
    unsigned long long nSize;             // 0x08
    const Record_1401914B0* begin() const { return pData; }
    const Record_1401914B0* end() const { return pData + nSize; }
};
struct Table_140761FF0;
struct D2DataTablesStrc
{
    char aUnk00[0x220];
    Table_140761FF0* pItemCodes;          // 0x220
    char aUnk228[0x1638];
    Records_1401914B0 tRecords1860;           // 0x1860
};
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
extern unsigned char g_0000000141C78ABF;        // 0x0000000141C78ABF

int sub_0000000140761FF0(const Table_140761FF0* pTable, unsigned int nKey);           // 0x0000000140761FF0
Record_14008A210* sub_000000014008A210(unsigned char nVersion, int nId);              // 0x000000014008A210
Record_14008A1A0* sub_000000014008A1A0(unsigned char nVersion, int nId);              // 0x000000014008A1A0
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);  // 0x0000000140214DE0
UnitHolder_140191270 sub_0000000140191270(int nQuality, int nClassId, int nFileIndex, bool bIdentified, int nItemLevel,
                                          bool bRequirements);                        // 0x0000000140191270
UnitHolder_140191270 sub_00000001401914B0(const Record_1401914B0* pRecord);           // 0x00000001401914B0

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

template <class F>
inline const Record_1401914B0* FindIf(const Record_1401914B0* pFirst, const Record_1401914B0* pLast, F fnMatch)
{
    for (; pFirst != pLast; ++pFirst)
        if (fnMatch(*pFirst))
            break;
    return pFirst;
}

inline const Record_1401914B0* FindRecord(unsigned char nVersion, int nId)
{
    const Records_1401914B0& tRows = DATATBLS_GetDataTables(nVersion)->tRecords1860;
    return FindIf(tRows.begin(), tRows.end(),
                  [nId](Record_1401914B0 tRecord) { return tRecord.wId == nId; });
}

inline int GetItemClass(unsigned char nVersion, unsigned int dwItemCode)
{
    return sub_0000000140761FF0(DATATBLS_GetDataTables(nVersion)->pItemCodes, dwItemCode);
}

// 0x0000000140190FC0
UnitHolder_140191270 sub_0000000140190FC0(unsigned char nKind, int nId, bool bIdentified, bool bRequirements)
{
    const unsigned char nVersion = g_0000000141C78ABF;
    int nQuality = 2;
    int nClassId = -1;
    int nItemLevel = 1;
    switch (nKind)
    {
    case 1:
    {
        Record_14008A210* pRecord = sub_000000014008A210(nVersion, nId);
        nClassId = GetItemClass(nVersion, pRecord->dwItemCode);
        Record_140214DE0* pItem = sub_0000000140214DE0(nVersion, nClassId);
        nItemLevel = pRecord->nLevel > pItem->nLevel ? pRecord->nLevel : pItem->nLevel;
        nQuality = 7;
        break;
    }
    case 0:
    {
        Record_14008A1A0* pRecord = sub_000000014008A1A0(nVersion, nId);
        nClassId = GetItemClass(nVersion, pRecord->dwItemCode);
        Record_140214DE0* pItem = sub_0000000140214DE0(nVersion, nClassId);
        nItemLevel = pRecord->nLevel > pItem->nLevel ? pRecord->nLevel : pItem->nLevel;
        nQuality = 5;
        break;
    }
    case 2:
        return sub_00000001401914B0(FindRecord(nVersion, nId));
    }
    if (nClassId == -1)
        return UnitHolder_140191270();
    return sub_0000000140191270(nQuality, nClassId, nId, bIdentified, nItemLevel, bRequirements);
}
