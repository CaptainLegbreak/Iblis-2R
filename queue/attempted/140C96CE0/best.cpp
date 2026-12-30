#include "D2Assert.h"
#include <new>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string with a buffer of its own; a negative capacity marks that the buffer is in use.
template<int N> struct String_140C96CE0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aBuffer[N];                        // 0x18

    ~String_140C96CE0()
    {
        if (nCapacity >= 0)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
// An entry of the chronicle's list.
struct Record_140C95E20
{
    unsigned char nKind;                    // 0x000
    unsigned short nId;                     // 0x002
    int nItem;                              // 0x004
    short n08;                              // 0x008
    const void* p10;                        // 0x010
    const void* p18;                        // 0x018
    long long n20;                          // 0x020
    long long n28;                          // 0x028
    unsigned short nName;                   // 0x030
    unsigned short n32;                     // 0x032
    unsigned char n34;                      // 0x034
    char aUnk0x35[3];                       // 0x035
    char aUnk0x38[0x18];                    // 0x038
    String_140C96CE0<0x10> sText;           // 0x050
    int nTime;                              // 0x078
    String_140C96CE0<0xA0> sName;           // 0x080
    char aUnk0x138[0xA4];                   // 0x138
    int n1DC;                               // 0x1DC
    bool bFound;                            // 0x1E0
    char aUnk0x1E1[7];                      // 0x1E1

    Record_140C95E20();   // 0x0000000140C95E20
    Record_140C95E20(Record_140C95E20&& tOther);   // 0x0000000140C985F0
};
struct OptionalRecord_140C96CE0
{
    union { Record_140C95E20 tValue; };     // 0x000
    bool bHasValue;                         // 0x1E8

    OptionalRecord_140C96CE0(Record_140C95E20&& t) : bHasValue(true) { new (&tValue) Record_140C95E20(static_cast<Record_140C95E20&&>(t)); }
    OptionalRecord_140C96CE0(OptionalRecord_140C96CE0&&);
    ~OptionalRecord_140C96CE0();
};

struct Table_140761FF0;
int sub_0000000140761FF0(const Table_140761FF0* pTable, unsigned int nKey);   // 0x0000000140761FF0
struct D2DataTablesStrc
{
    char unk0x000[0x220];
    Table_140761FF0* pItemCodes;            // 0x220
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnk0x08;                         // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF
struct Record_140214DE0
{
    char pad00[0xFC];
    unsigned short nNameString;             // 0xFC
};
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
struct Value12_14029DB30
{
    char aUnk0x00[6];                       // 0x00
    unsigned short n06;                     // 0x06
    int n08;                                // 0x08
};
struct Sets_14029BE40;
Value12_14029DB30* sub_000000014029BE40(Sets_14029BE40* pSets, unsigned char nSet, unsigned int nKey);   // 0x000000014029BE40

// A unique or set item as the tables have it.
struct Item_140C96CE0
{
    short nId;                     // 0x000
    char aUnk0x002[0x22];                   // 0x002
    unsigned short nNameString;             // 0x024
    char aUnk0x026[2];                      // 0x026
    unsigned int nCode;                     // 0x028
    char aUnk0x02C[4];                      // 0x02C
    unsigned char n30;                      // 0x030
    char aUnk0x031[0x67];                   // 0x031
    char a98[0x90];                         // 0x098
    char a128[0x90];                        // 0x128
};
struct ChronicleListViewModel
{
    OptionalRecord_140C96CE0 sub_0000000140C96CE0(const Item_140C96CE0* pItem);

    char aUnk0x00[0x88];                    // 0x00
    unsigned short n88;                     // 0x88
    unsigned char nSet;                     // 0x8A
    char aUnk0x8B[5];                       // 0x8B
    Sets_14029BE40* pChronicle;             // 0x90

    void FillFound(Record_140C95E20& t)
    {
        if (!pChronicle)
            return;
        Value12_14029DB30* const pFound = sub_000000014029BE40(pChronicle, nSet, t.nId);
        if (pFound)
        {
            t.bFound = true;
            t.nTime = pFound->n08;
            t.n32 = pFound->n06;
        }
    }
};
void sub_0000000140C96ED0(ChronicleListViewModel* pModel, Record_140C95E20* pRecord);   // 0x0000000140C96ED0

inline const D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int GetItemFromCode(unsigned char nVersion, unsigned int nCode)
{
    return sub_0000000140761FF0(DATATBLS_GetDataTables(nVersion)->pItemCodes, nCode);
}

// Makes the list entry for an item: its name shows once it has been found, the plain item's name before.
// 0x0000000140C96CE0
OptionalRecord_140C96CE0 ChronicleListViewModel::sub_0000000140C96CE0(const Item_140C96CE0* pItem)
{
    const unsigned char nVersion = g_0000000141C78ABF;
    const int nItem = GetItemFromCode(nVersion, pItem->nCode);
    Record_140C95E20 tRecord;
    tRecord.nId = pItem->nId;
    tRecord.n1DC = 1;
    tRecord.nKind = 0;
    FillFound(tRecord);
    if (tRecord.bFound)
    {
        tRecord.nName = pItem->nNameString;
    }
    else
    {
        Record_140214DE0* const pRecord = sub_0000000140214DE0(nVersion, nItem);
        if (pRecord)
            tRecord.nName = pRecord->nNameString;
    }
    tRecord.nItem = nItem;
    tRecord.n08 = n88;
    tRecord.p10 = pItem->a98;
    tRecord.p18 = pItem->a128;
    tRecord.n20 = 9;
    tRecord.n34 = pItem->n30;
    tRecord.n28 = 10;
    sub_0000000140C96ED0(this, &tRecord);
    return OptionalRecord_140C96CE0(static_cast<Record_140C95E20&&>(tRecord));
}
