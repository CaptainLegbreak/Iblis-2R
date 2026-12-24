extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include "D2Assert.h"

namespace std
{
template <class T> const T& max(const T& a, const T& b) { return a < b ? b : a; }
template <class T> const T& min(const T& a, const T& b) { return b < a ? b : a; }
}

struct D2DataTablesStrc
{
    char _unk0x00[0x14E0];
    int* pLimit_1500;                 // 0x1500
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused08;
};
// iblis: differs each slot is 0x10 bytes (the index is scaled by 16)
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

struct Owner_14024B450
{
    char _unk0x00[0x1BD];
    unsigned char nVersion;         // 0x1BD
};

struct Entry_14024B450
{
    char _unk0x00[0x40];
    int nValue;                     // 0x38
    char _unk0x3C[0x8];
    int nIndex;                     // 0x44
};

int sub_000000014024B130(Owner_14024B450* pOwner, Entry_14024B450* pEntry, unsigned char nArg);   // 0x000000014024B130
// iblis: differs this unit declares it on its own view of the same types

// 0x000000014024B450
int sub_000000014024B450(Owner_14024B450* pOwner, Entry_14024B450* pEntry, int bAdd, unsigned char nArg)
{
    if (!pOwner || !pEntry)
        return 0;

    // non-original: held in a one-member struct, which gives the original's register choice
    struct Holder_nValue { int value; };
    Holder_nValue t_nValue;
    t_nValue.value = pEntry->nValue;
    if (bAdd && pEntry->nIndex == -1)
        t_nValue.value += sub_000000014024B130(pOwner, pEntry, nArg);

    D2_ASSERT(pOwner->nVersion >= 1 && pOwner->nVersion <= 3);
    int* pMax = g_aDataTables[pOwner->nVersion].pDataTables->pLimit_1500;
    int nResult = t_nValue.value > 0 ? t_nValue.value : 0;
    if (nResult < *pMax)
        return nResult;
    // non-original: volatile read, keeps the original's second load behind the branch
    return *(int volatile*)pMax;
}
