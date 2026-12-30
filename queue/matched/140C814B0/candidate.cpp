#include "D2Assert.h"
struct Element_140C82560
{
    short nId;                              // 0x000
    char pad002[0x13E];
    char nCategory;                         // 0x140
    char pad141[3];
};
struct Records_140C814B0
{
    Element_140C82560* pData;               // 0x00
    unsigned long long nSize;               // 0x08

    Element_140C82560* begin() const { return pData; }
    Element_140C82560* end() const { return pData + nSize; }
};
struct D2DataTablesStrc
{
    char pad0000[0x1258];
    Records_140C814B0 tRecords1258;             // 0x1258
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF
struct Vector_140C82560
{
    Element_140C82560* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;

    void PushBack(const Element_140C82560& tValue);   // 0x0000000140C82560
    void Clear() { nSize = 0; }
};
struct GrowArray_1400D6190;
void sub_00000001400D60E0(GrowArray_1400D6190* pArray, unsigned long long nMinimum);   // 0x00000001400D60E0
struct Ids_140C814B0
{
    int* pData;                             // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bFixed : 1;

    void PushBack(const int& nValue)
    {
        unsigned long long nIndex = &nValue - pData;
        if (nSize == nCapacity)
            sub_00000001400D60E0(reinterpret_cast<GrowArray_1400D6190*>(this), nCapacity + 1);
        int* pDst = pData + nSize;
        if (nIndex < nSize)
            *pDst = pData[nIndex];
        else
            *pDst = nValue;
        ++nSize;
    }
    void Clear() { nSize = 0; }
};
struct Owner_140C81860
{
    char pad000[0x178];
    Vector_140C82560 tFirst;                // 0x178
    Vector_140C82560 tSecond;               // 0x190
    char pad1A8[0x18];
    Ids_140C814B0 tIds;                     // 0x1C0
};
void sub_0000000140C81670(Owner_140C81860* pOwner, Element_140C82560* pRecord);   // 0x0000000140C81670
int sub_0000000140C81860(Owner_140C81860* pOwner, short* pId);   // 0x0000000140C81860

inline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// Fills the lists of a panel anew: the records of the first category, and the ones of the second with the ids of those that the player has.
// 0x0000000140C814B0
void sub_0000000140C814B0(Owner_140C81860* pOwner)
{
    pOwner->tFirst.Clear();
    pOwner->tSecond.Clear();
    D2DataTablesStrc* pTables = DATATBLS_GetDataTables(g_0000000141C78ABF);
    for (Element_140C82560& tRecord : pTables->tRecords1258)
    {
        if (tRecord.nCategory == 1)
        {
            pOwner->tFirst.PushBack(tRecord);
            sub_0000000140C81670(pOwner, &tRecord);
        }
    }
    pOwner->tIds.Clear();
    for (Element_140C82560& tRecord : pTables->tRecords1258)
    {
        if (tRecord.nCategory == 2)
        {
            pOwner->tSecond.PushBack(tRecord);
            if (sub_0000000140C81860(pOwner, &tRecord.nId))
            {
                sub_0000000140C81670(pOwner, &tRecord);
                pOwner->tIds.PushBack(tRecord.nId);
            }
        }
    }
}
