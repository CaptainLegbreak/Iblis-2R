#include "D2Assert.h"

// Walks the 128 buckets of pending unit entries: frees each entry, then, if its unit still exists, refreshes a
// monster through 0x1401363E0 or runs an object's client function from the table at 0x141607760.
struct Unit
{
    int type;                               // 0x00
    unsigned int classId;                   // 0x04
    char aUnk08[0x1BD - 0x08];
    unsigned char tableIndex;               // 0x1BD
};
Unit* sub_000000014006E4F0(int nUnitId, int nUnitType);   // 0x000000014006E4F0
// iblis: differs this caller reads the unit the lookup returns

struct D2TxtRecord_000000014029C050;
D2TxtRecord_000000014029C050* sub_000000014029C050(unsigned char,unsigned); // 0x000000014029C050
struct ObjectRecord_140072130
{
    char aUnk000[0x15F];
    unsigned char nClientFn;                // 0x15F
};

struct Entry_140072130
{
    int nUnitType;                          // 0x00
    char aUnk04[4];
    int nUnitId;                            // 0x08
    char aUnk0C[0x158 - 0x0C];
    Entry_140072130* pNext;                 // 0x158
};
void sub_00000001400CB2F0(Entry_140072130* pEntry);   // 0x00000001400CB2F0
void sub_00000001401363E0(Unit* pUnit);   // 0x00000001401363E0

typedef void (*ClientFn_140072130)(Unit* pUnit);
extern ClientFn_140072130 const g_0000000141607760[];   // 0x0000000141607760

// 0x0000000140072130
void sub_0000000140072130(Entry_140072130** ppBuckets)
{
    for (long long i = 0; i < 0x80; ++i)
    {
        for (Entry_140072130* pEntry = ppBuckets[i]; pEntry; )
        {
            Entry_140072130* pNext = pEntry->pNext;
            int nUnitId = pEntry->nUnitId;
            int nUnitType = pEntry->nUnitType;
            sub_00000001400CB2F0(pEntry);
            Unit* pUnit = sub_000000014006E4F0(nUnitId, nUnitType);
            if (pUnit)
            {
                if (pUnit->type == 1)
                    sub_00000001401363E0(pUnit);
                else if (pUnit->type == 2)
                {
                    ObjectRecord_140072130* pRecord = (ObjectRecord_140072130*)sub_000000014029C050(pUnit->tableIndex, pUnit->classId);
                    unsigned char nFn = pRecord->nClientFn;
                    D2_ASSERT(nFn < 0x13);
                    if (nFn)
                        g_0000000141607760[nFn](pUnit);
                }
            }
            pEntry = pNext;
        }
    }
}
