#include "D2Assert.h"

namespace std
{
template <class T> const T& max(const T& a, const T& b) { return a < b ? b : a; }
template <class T> const T& min(const T& a, const T& b) { return b < a ? b : a; }
}

struct D2DataTablesStrc
{
    char _unk0x00[0x1500];
    int* pMaxValue;                 // 0x1500
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused08;
};
// iblis: differs each slot is 0x10 bytes (the index is scaled by 16)
extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40

struct Owner_1402924A0
{
    char _unk0x00[0x1BD];
    unsigned char nVersion;         // 0x1BD
};

struct Entry_1402924A0
{
    char _unk0x00[0x38];
    int nValue;                     // 0x38
    char _unk0x3C[0x8];
    int nIndex;                     // 0x44
};

int sub_0000000140292180(Owner_1402924A0* pOwner, Entry_1402924A0* pEntry, unsigned char nArg);   // 0x0000000140292180

// 0x00000001402924A0
int sub_00000001402924A0(Owner_1402924A0* pOwner, Entry_1402924A0* pEntry, int bAdd, unsigned char nArg)
{
    if (!pOwner || !pEntry)
        return 0;

    int nValue = pEntry->nValue;
    if (bAdd && pEntry->nIndex == -1)
        nValue += sub_0000000140292180(pOwner, pEntry, nArg);

    D2_ASSERT(pOwner->nVersion >= 1 && pOwner->nVersion <= 3);
    int* pMax = g_0000000141E14C40[pOwner->nVersion].pDataTables->pMaxValue;
    int nResult = nValue > 0 ? nValue : 0;
    return std::min(nResult, *pMax);
}
